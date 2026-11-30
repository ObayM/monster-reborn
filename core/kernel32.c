/* kernel32 shims: handles, files, memory, threads/sync, TLS, time, locale, modules, SEH. */
#define _GNU_SOURCE
#include "win.h"
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>
#include <errno.h>
#include <fnmatch.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <strings.h>
#include <ctype.h>
#include <malloc.h>

extern char g_exe_name[256], g_cmdline_args[512];
extern uint8_t *g_image;
void *pe_resource_root(void);
DWORD w_GetCurrentThreadId_impl(void);
static void find_free(void *f);

/* ======================= handles ======================= */
#define MAX_HANDLES 4096
static struct hobj g_handles[MAX_HANDLES];
static pthread_mutex_t g_hlock = PTHREAD_MUTEX_INITIALIZER;
#define HBASE 0x1000
HANDLE handle_new(enum htype type, void *data) {
    pthread_mutex_lock(&g_hlock);
    for (int i = 1; i < MAX_HANDLES; i++) if (g_handles[i].type == H_FREE) {
        g_handles[i].type = type; g_handles[i].data = data;
        pthread_mutex_unlock(&g_hlock);
        return (HANDLE)(uintptr_t)(HBASE + i * 4);
    }
    pthread_mutex_unlock(&g_hlock);
    yfatal("out of handles");
}
struct hobj *handle_get(HANDLE h, enum htype type) {
    uintptr_t v = (uintptr_t)h;
    if (v < HBASE || v >= HBASE + MAX_HANDLES * 4 || (v & 3)) return NULL;
    struct hobj *o = &g_handles[(v - HBASE) / 4];
    if (o->type == H_FREE || (type && o->type != type)) return NULL;
    return o;
}
void handle_free(HANDLE h) { struct hobj *o = handle_get(h, 0); if (o) o->type = H_FREE; }

/* ======================= sync primitives ======================= */
static pthread_mutex_t g_sync = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_sync_cv = PTHREAD_COND_INITIALIZER;
struct event { int manual, signaled; };
struct mutexo { DWORD owner; int count; };
struct thread { pthread_t pt; DWORD tid; int done, started; DWORD exit_code; void *proc, *param; int suspended; int det_idx; void *stack; int reaped; };

static int obj_signaled(struct hobj *o, DWORD me) {
    switch (o->type) {
    case H_EVENT: return ((struct event *)o->data)->signaled;
    case H_MUTEX: { struct mutexo *m = o->data; return m->count == 0 || m->owner == me; }
    case H_THREAD: return ((struct thread *)o->data)->done;
    case H_PROCESS: return 0;
    default: return 1;
    }
}
static void obj_acquire(struct hobj *o, DWORD me) {
    if (o->type == H_EVENT) { struct event *e = o->data; if (!e->manual) e->signaled = 0; }
    else if (o->type == H_MUTEX) { struct mutexo *m = o->data; m->owner = me; m->count++; }
}

WAPI("kernel32.dll", HANDLE, CreateEventA, (void *sa, BOOL manual, BOOL initial, const char *name)) {
    struct event *e = (calloc)(1, sizeof *e); e->manual = manual; e->signaled = initial;
    return handle_new(H_EVENT, e);
}
WAPI("kernel32.dll", BOOL, SetEvent, (HANDLE h)) {
    struct hobj *o = handle_get(h, H_EVENT); if (!o) return FALSE;
    pthread_mutex_lock(&g_sync); ((struct event *)o->data)->signaled = 1;
    pthread_cond_broadcast(&g_sync_cv); pthread_mutex_unlock(&g_sync); return TRUE;
}
void win_set_event(HANDLE h) { w_SetEvent(h); }
WAPI("kernel32.dll", HANDLE, CreateMutexA, (void *sa, BOOL owner, const char *name)) {
    struct mutexo *m = (calloc)(1, sizeof *m);
    if (owner) { m->owner = w_GetCurrentThreadId_impl(); m->count = 1; }
    set_last_error(0);
    return handle_new(H_MUTEX, m);
}
WAPI("kernel32.dll", BOOL, ReleaseMutex, (HANDLE h)) {
    struct hobj *o = handle_get(h, H_MUTEX); if (!o) return FALSE;
    pthread_mutex_lock(&g_sync);
    struct mutexo *m = o->data; if (m->count > 0) m->count--;
    pthread_cond_broadcast(&g_sync_cv); pthread_mutex_unlock(&g_sync); return TRUE;
}
struct wctx { struct hobj *o; DWORD me; };
static int wctx_ready(void *a) { struct wctx *c = a; return obj_signaled(c->o, c->me); }
WAPI("kernel32.dll", DWORD, WaitForSingleObject, (HANDLE h, DWORD ms)) {
    struct hobj *o = handle_get(h, 0);
    if (!o) return 0xFFFFFFFF;
    DWORD me = cur_teb()->tid;
    if (g_det) {
        struct wctx c = { o, me };
        if (ms == 0) { if (!wctx_ready(&c)) { det_time_query(); return 0x102; } }
        else if (!det_wait(wctx_ready, &c, ms)) return 0x102;
        obj_acquire(o, me);
        return 0;
    }
    struct timespec dl; clock_gettime(CLOCK_REALTIME, &dl);
    if (ms != 0xFFFFFFFF) { dl.tv_sec += ms / 1000; dl.tv_nsec += (ms % 1000) * 1000000L; if (dl.tv_nsec >= 1000000000L) { dl.tv_sec++; dl.tv_nsec -= 1000000000L; } }
    pthread_mutex_lock(&g_sync);
    while (!obj_signaled(o, me)) {
        if (ms == 0) { pthread_mutex_unlock(&g_sync); return 0x102; }
        int r = ms == 0xFFFFFFFF ? pthread_cond_wait(&g_sync_cv, &g_sync) : pthread_cond_timedwait(&g_sync_cv, &g_sync, &dl);
        if (r == ETIMEDOUT && !obj_signaled(o, me)) { pthread_mutex_unlock(&g_sync); return 0x102; }
    }
    obj_acquire(o, me);
    pthread_mutex_unlock(&g_sync);
    return 0;
}

/* CRITICAL_SECTION: we keep a recursive pthread mutex pointer in the LockSemaphore slot (offset 16). */
static pthread_mutex_t *cs_mutex(void *cs) {
    pthread_mutex_t **slot = (pthread_mutex_t **)((uint8_t *)cs + 16);
    if (!*slot) {
        pthread_mutex_lock(&g_sync);
        if (!*slot) {
            pthread_mutex_t *m = (malloc)(sizeof *m); pthread_mutexattr_t a;
            pthread_mutexattr_init(&a); pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE);
            pthread_mutex_init(m, &a); *slot = m;
        }
        pthread_mutex_unlock(&g_sync);
    }
    return *slot;
}
/* deterministic mode: owner + recursion count, contention blocks through the scheduler */
struct dcs { DWORD owner; int count; };
static int dcs_free(void *a) { return ((struct dcs *)a)->owner == 0; }
static struct dcs *cs_det(void *cs) { struct dcs **slot = (struct dcs **)((uint8_t *)cs + 16); if (!*slot) *slot = calloc(1, sizeof(struct dcs)); return *slot; }
WAPI("kernel32.dll", void, InitializeCriticalSection, (void *cs)) { memset(cs, 0, 24); if (g_det) cs_det(cs); else cs_mutex(cs); }
WAPI("kernel32.dll", void, DeleteCriticalSection, (void *cs)) { }
WAPI("kernel32.dll", void, EnterCriticalSection, (void *cs)) {
    if (!g_det) { pthread_mutex_lock(cs_mutex(cs)); return; }
    struct dcs *c = cs_det(cs); DWORD me = cur_teb()->tid;
    while (c->owner && c->owner != me) det_wait(dcs_free, c, 0xFFFFFFFF);
    c->owner = me; c->count++;
}
WAPI("kernel32.dll", void, LeaveCriticalSection, (void *cs)) {
    if (!g_det) { pthread_mutex_unlock(cs_mutex(cs)); return; }
    struct dcs *c = cs_det(cs);
    if (--c->count <= 0) { c->count = 0; c->owner = 0; }
}
WAPI("kernel32.dll", LONG, InterlockedIncrement, (LONG *p)) { return __sync_add_and_fetch(p, 1); }
WAPI("kernel32.dll", LONG, InterlockedDecrement, (LONG *p)) { return __sync_sub_and_fetch(p, 1); }
WAPI("kernel32.dll", LONG, InterlockedExchange, (LONG *p, LONG v)) { return __sync_lock_test_and_set(p, v); }

/* ======================= threads ======================= */
DWORD w_GetCurrentThreadId_impl(void) { return cur_teb()->tid; }
WAPI("kernel32.dll", DWORD, GetCurrentThreadId, (void)) { return cur_teb()->tid; }
static void *thread_main(void *arg) {
    struct thread *t = arg;
    TEB *teb = teb_create(t->stack, t->det_idx);
#ifdef __i386__
    { uint16_t cw = 0x27f; __asm__ volatile("fldcw %0" :: "m"(cw)); } /* 53-bit precision, as on Windows */
#endif
    pthread_mutex_lock(&g_sync);
    t->tid = teb->tid; t->started = 1;
    pthread_cond_broadcast(&g_sync_cv);
    if (!g_det) while (t->suspended) pthread_cond_wait(&g_sync_cv, &g_sync);
    pthread_mutex_unlock(&g_sync);
    if (g_det) det_thread_enter(t->det_idx);
    DWORD rc = guest_start((uint32_t)t->proc, (uint32_t)t->param, (uint32_t)GUEST_STACK_TOP(t->stack) - 64);
    pthread_mutex_lock(&g_sync); t->done = 1; t->exit_code = rc; pthread_cond_broadcast(&g_sync_cv); pthread_mutex_unlock(&g_sync);
    if (g_det) det_thread_exit();
    return NULL;
}
WAPI("kernel32.dll", HANDLE, CreateThread, (void *sa, DWORD stack, void *proc, void *param, DWORD flags, DWORD *tid)) {
    struct thread *t = (calloc)(1, sizeof *t);
    t->proc = proc; t->param = param; t->suspended = (flags & 4) != 0;
    pthread_attr_t a; pthread_attr_init(&a);
    /* fixed-address stacks; finished threads are joined here so their stacks can be reused */
    static struct thread *all[256]; static int nall;
    int keep = 0;
    for (int i = 0; i < nall; i++) {
        if (all[i]->done) { pthread_join(all[i]->pt, NULL); ystack_free(all[i]->stack); all[i]->stack = NULL; all[i]->reaped = 1; continue; }
        all[keep++] = all[i];
    }
    nall = keep;
    if (nall == 256) yfatal("more than 256 live threads");
    all[nall++] = t;
    if (g_det) t->det_idx = det_thread_new(t->suspended);
    t->stack = ystack_alloc();
#ifdef __EMSCRIPTEN__
    pthread_attr_setstacksize(&a, 4 << 20);   /* translated game code recurses on the host stack */
#else
    pthread_attr_setstack(&a, HOST_STACK_LO(t->stack), (uint8_t *)t->stack + STACK_SLOT - HOST_STACK_LO(t->stack));
#endif
    if (pthread_create(&t->pt, &a, thread_main, t)) { (free)(t); return NULL; }
    pthread_attr_destroy(&a);
    pthread_mutex_lock(&g_sync); while (!t->started) pthread_cond_wait(&g_sync_cv, &g_sync); pthread_mutex_unlock(&g_sync);
    if (tid) *tid = t->tid;
    TRACE("CreateThread proc=%p tid=%u suspended=%d", proc, t->tid, t->suspended);
    return handle_new(H_THREAD, t);
}
WAPI("kernel32.dll", DWORD, ResumeThread, (HANDLE h)) {
    struct hobj *o = handle_get(h, H_THREAD); if (!o) return (DWORD)-1;
    struct thread *t = o->data;
    pthread_mutex_lock(&g_sync); DWORD prev = t->suspended; t->suspended = 0; pthread_cond_broadcast(&g_sync_cv); pthread_mutex_unlock(&g_sync);
    if (g_det) det_thread_resume(t->det_idx);
    return prev;
}
WAPI("kernel32.dll", void, ExitThread, (DWORD code)) {
    /* find our thread object and mark it done */
    DWORD me = cur_teb()->tid;
    pthread_mutex_lock(&g_sync);
    for (int i = 1; i < MAX_HANDLES; i++)
        if (g_handles[i].type == H_THREAD && ((struct thread *)g_handles[i].data)->tid == me) {
            ((struct thread *)g_handles[i].data)->done = 1; ((struct thread *)g_handles[i].data)->exit_code = code;
        }
    pthread_cond_broadcast(&g_sync_cv); pthread_mutex_unlock(&g_sync);
    if (g_det) det_thread_exit();
    pthread_exit(NULL);
}
uint32_t interp_esp(void);
WAPI("kernel32.dll", void, ExitProcess, (UINT code)) {
    ylog("ExitProcess(%u)", code);
    if (g_trace && g_interp) {   /* where the game decided to quit */
        const uint32_t *sp = (const uint32_t *)(uintptr_t)interp_esp();
        for (int i = 0, n = 0; i < 2048 && n < 12; i++) if (sp[i] >= 0x401000 && sp[i] < 0x5da000) { ylog("  return address on stack: %08x", sp[i]); n++; }
    }
    det_trace_flush(); fflush(NULL); host_exit(code);
}
WAPI("kernel32.dll", HANDLE, GetCurrentProcess, (void)) { return (HANDLE)(intptr_t)-1; }
WAPI("kernel32.dll", BOOL, TerminateProcess, (HANDLE h, UINT code)) { ylog("TerminateProcess(%u)", code); det_trace_flush(); fflush(NULL); host_exit(code); }
WAPI("kernel32.dll", BOOL, CloseHandle, (HANDLE h)) {
    struct hobj *o = handle_get(h, 0); if (!o) return FALSE;
    if (o->type == H_FILE) close((int)(intptr_t)o->data);
    if (o->type == H_FIND) find_free(o->data);
    handle_free(h); return TRUE;
}

/* ======================= TLS / errors ======================= */
static uint64_t g_tls_used;
WAPI("kernel32.dll", DWORD, TlsAlloc, (void)) {
    for (int i = 0; i < 64; i++) if (!(g_tls_used & (1ULL << i))) { g_tls_used |= 1ULL << i; return i; }
    return 0xFFFFFFFF;
}
WAPI("kernel32.dll", void *, TlsGetValue, (DWORD i)) { cur_teb()->last_error = 0; return i < 64 ? cur_teb()->tls_slots[i] : NULL; }
WAPI("kernel32.dll", BOOL, TlsSetValue, (DWORD i, void *v)) { if (i >= 64) return FALSE; cur_teb()->tls_slots[i] = v; return TRUE; }
WAPI("kernel32.dll", DWORD, GetLastError, (void)) { return cur_teb()->last_error; }
WAPI("kernel32.dll", void, SetLastError, (DWORD e)) { cur_teb()->last_error = e; }

/* ======================= memory ======================= */
/* Heap blocks carry a 16-byte header with the requested size so HeapSize is exact. */
static void *hblk_alloc(size_t n, int zero) { size_t *p = zero ? calloc(1, n + 16) : malloc(n + 16); if (!p) return NULL; p[0] = n; p[1] = 0x48454150; return (uint8_t *)p + 16; }
static size_t *hblk_hdr(void *p) { return (size_t *)((uint8_t *)p - 16); }
WAPI("kernel32.dll", HANDLE, HeapCreate, (DWORD opts, DWORD init, DWORD max)) { return handle_new(H_HEAP, NULL); }
WAPI("kernel32.dll", BOOL, HeapDestroy, (HANDLE h)) { handle_free(h); return TRUE; }
WAPI("kernel32.dll", void *, HeapAlloc, (HANDLE h, DWORD flags, DWORD n)) { return hblk_alloc(n, flags & 8); }
WAPI("kernel32.dll", BOOL, HeapFree, (HANDLE h, DWORD flags, void *p)) { if (p) free(hblk_hdr(p)); return TRUE; }
WAPI("kernel32.dll", DWORD, HeapSize, (HANDLE h, DWORD flags, void *p)) { return p ? hblk_hdr(p)[0] : (DWORD)-1; }
WAPI("kernel32.dll", void *, HeapReAlloc, (HANDLE h, DWORD flags, void *p, DWORD n)) {
    if (!p) return hblk_alloc(n, flags & 8);
    if (flags & 0x10) /* HEAP_REALLOC_IN_PLACE_ONLY */ { return n <= hblk_hdr(p)[0] ? (hblk_hdr(p)[0] = n, p) : NULL; }
    size_t old = hblk_hdr(p)[0];
    size_t *q = realloc(hblk_hdr(p), n + 16); if (!q) return NULL;
    if ((flags & 8) && n > old) memset((uint8_t *)q + 16 + old, 0, n - old);
    q[0] = n; return (uint8_t *)q + 16;
}
WAPI("kernel32.dll", HGLOBAL, GlobalAlloc, (UINT flags, DWORD n)) { return hblk_alloc(n, flags & 0x40); }
WAPI("kernel32.dll", HGLOBAL, GlobalFree, (HGLOBAL h)) { if (h) free(hblk_hdr(h)); return NULL; }
WAPI("kernel32.dll", DWORD, GlobalSize, (HGLOBAL h)) { return h ? hblk_hdr(h)[0] : 0; }
WAPI("kernel32.dll", HGLOBAL, GlobalReAlloc, (HGLOBAL h, DWORD n, UINT flags)) { return w_HeapReAlloc(NULL, (flags & 0x40) ? 8 : 0, h, n); }
WAPI("kernel32.dll", HLOCAL, LocalFree, (HLOCAL h)) { if (h) free(hblk_hdr(h)); return NULL; }
WAPI("kernel32.dll", void *, LocalLock, (HLOCAL h)) { return h; }
WAPI("kernel32.dll", BOOL, LocalUnlock, (HLOCAL h)) { return TRUE; }

#define MEM_COMMIT 0x1000
#define MEM_RESERVE 0x2000
#define MEM_DECOMMIT 0x4000
#define MEM_RELEASE 0x8000
struct vregion { uint8_t *base; size_t size; };
static struct vregion g_vreg[1024];
WAPI("kernel32.dll", void *, VirtualAlloc, (void *addr, DWORD size, DWORD type, DWORD prot)) {
    if (!addr) {
        size_t sz = (size + 0xffff) & ~0xffff;
        void *p = ycalloc_aligned(sz, 0x10000);
        for (int i = 0; i < 1024; i++) if (!g_vreg[i].base) { g_vreg[i].base = p; g_vreg[i].size = sz; break; }
        return p;
    }
    /* regions come from the game heap, which stays readable/writable: the per-frame heap hash reads all
     * of it, and the game never relies on access faults */
    return addr;
}
WAPI("kernel32.dll", BOOL, VirtualFree, (void *addr, DWORD size, DWORD type)) {
    if (type & MEM_RELEASE) {
        for (int i = 0; i < 1024; i++) if (g_vreg[i].base == addr) {
            free(addr); g_vreg[i].base = NULL; return TRUE;
        }
        return FALSE;
    }
    uintptr_t a = (uintptr_t)addr & ~0xfff, e = ((uintptr_t)addr + size + 0xfff) & ~0xfff;
    madvise((void *)a, e - a, MADV_DONTNEED);   /* decommit: pages read back as zero */
    return TRUE;
}
WAPI("kernel32.dll", BOOL, IsBadReadPtr, (const void *p, UINT n)) { return p == NULL && n; }
WAPI("kernel32.dll", BOOL, IsBadWritePtr, (void *p, UINT n)) { return p == NULL && n; }
WAPI("kernel32.dll", BOOL, IsBadCodePtr, (void *p)) { return p == NULL; }

/* ======================= strings / locale ======================= */
static const uint16_t cp1252_hi[32] = {
    0x20AC,0x81,0x201A,0x0192,0x201E,0x2026,0x2020,0x2021,0x02C6,0x2030,0x0160,0x2039,0x0152,0x8D,0x017D,0x8F,
    0x90,0x2018,0x2019,0x201C,0x201D,0x2022,0x2013,0x2014,0x02DC,0x2122,0x0161,0x203A,0x0153,0x9D,0x017E,0x0178 };
static WCHAR cp_to_w(BYTE c) { return (c >= 0x80 && c < 0xa0) ? cp1252_hi[c - 0x80] : c; }
static int w_to_cp(WCHAR w) {
    if (w < 0x80 || (w >= 0xa0 && w < 0x100)) return w;
    for (int i = 0; i < 32; i++) if (cp1252_hi[i] == w) return 0x80 + i;
    return -1;
}
size_t wstrlen(const WCHAR *s) { size_t n = 0; while (s[n]) n++; return n; }
int mb_to_wide(const char *s, int slen, WCHAR *out, int outlen) {
    if (slen < 0) slen = strlen(s) + 1;
    if (!outlen) return slen;
    int n = slen < outlen ? slen : outlen;
    for (int i = 0; i < n; i++) out[i] = cp_to_w((BYTE)s[i]);
    return n;
}
int wide_to_mb(const WCHAR *s, int slen, char *out, int outlen) {
    if (slen < 0) slen = wstrlen(s) + 1;
    if (!outlen) return slen;
    int n = slen < outlen ? slen : outlen;
    for (int i = 0; i < n; i++) { int c = w_to_cp(s[i]); out[i] = c < 0 ? '?' : c; }
    return n;
}
static int utf8_to_wide(const char *s, int slen, WCHAR *out, int outlen) {
    if (slen < 0) slen = strlen(s) + 1;
    int n = 0;
    for (int i = 0; i < slen;) {
        uint32_t c = (BYTE)s[i++];
        if (c >= 0xc0) { int extra = c >= 0xf0 ? 3 : c >= 0xe0 ? 2 : 1; c &= 0x3f >> extra; while (extra-- && i < slen) c = (c << 6) | (s[i++] & 0x3f); }
        if (outlen) { if (n >= outlen) break; out[n] = c > 0xffff ? '?' : c; }
        n++;
    }
    return n;
}
WAPI("kernel32.dll", int, MultiByteToWideChar, (UINT cp, DWORD flags, const char *mb, int mbn, WCHAR *w, int wn)) {
    if (cp == 65001) return utf8_to_wide(mb, mbn, w, wn);
    return mb_to_wide(mb, mbn, w, wn);
}
WAPI("kernel32.dll", int, WideCharToMultiByte, (UINT cp, DWORD flags, const WCHAR *w, int wn, char *mb, int mbn, const char *def, BOOL *used)) {
    if (used) *used = FALSE;
    return wide_to_mb(w, wn, mb, mbn);
}
WAPI("kernel32.dll", UINT, GetACP, (void)) { return 1252; }
WAPI("kernel32.dll", UINT, GetOEMCP, (void)) { return 437; }
WAPI("kernel32.dll", BOOL, GetCPInfo, (UINT cp, BYTE *info)) { memset(info, 0, 20); *(UINT *)info = 1; info[4] = '?'; return TRUE; }
WAPI("kernel32.dll", BOOL, IsValidCodePage, (UINT cp)) { return cp == 1252 || cp == 437 || cp == 65001; }
WAPI("kernel32.dll", LCID, GetUserDefaultLCID, (void)) { return 0x409; }
WAPI("kernel32.dll", BOOL, IsValidLocale, (LCID l, DWORD f)) { return TRUE; }
WAPI("kernel32.dll", BOOL, EnumSystemLocalesA, (void *proc, DWORD flags)) {
    static char *lc; if (!lc) { lc = malloc(9); strcpy(lc, "00000409"); }
    GCALL(CONV_STD, proc, lc); return TRUE;
}
static int locale_info(LCID lcid, DWORD type, char *buf, int n) {
    const char *v;
    switch (type & 0xffff) {
    case 0x1: v = "0409"; break;              /* LOCALE_ILANGUAGE */
    case 0x3: v = "ENU"; break;               /* LOCALE_SABBREVLANGNAME */
    case 0x7: v = "USA"; break;               /* LOCALE_SABBREVCTRYNAME */
    case 0xb: v = "437"; break;               /* LOCALE_IDEFAULTCODEPAGE */
    case 0x1004: v = "1252"; break;           /* LOCALE_IDEFAULTANSICODEPAGE */
    case 0x5: v = "1"; break;                 /* LOCALE_ICOUNTRY */
    case 0xe: v = "."; break; case 0xf: v = ","; break; case 0x10: v = "3;0"; break;
    case 0x1001: v = "English"; break; case 0x1002: v = "United States"; break;
    default: v = ""; TRACE("GetLocaleInfo type %x", type);
    }
    int len = strlen(v) + 1;
    if (!n) return len;
    if (n < len) return 0;
    memcpy(buf, v, len); return len;
}
WAPI("kernel32.dll", int, GetLocaleInfoA, (LCID l, DWORD t, char *buf, int n)) { return locale_info(l, t, buf, n); }
WAPI("kernel32.dll", int, GetLocaleInfoW, (LCID l, DWORD t, WCHAR *buf, int n)) {
    char tmp[128]; int len = locale_info(l, t, tmp, sizeof tmp);
    if (!n) return len; if (n < len) return 0;
    for (int i = 0; i < len; i++) buf[i] = (BYTE)tmp[i];
    return len;
}
static WORD ctype1(WCHAR c) {
    WORD t = 0;
    if (c < 0x80) {
        if (isupper(c)) t |= 1; if (islower(c)) t |= 2; if (isdigit(c)) t |= 4; if (isspace(c)) t |= 8;
        if (ispunct(c)) t |= 0x10; if (iscntrl(c)) t |= 0x20; if (c == ' ' || c == '\t') t |= 0x40;
        if (isxdigit(c)) t |= 0x80; if (isalpha(c)) t |= 0x100;
    } else if (c >= 0xc0 && c <= 0x24f) { t |= 0x100 | ((c >= 0xc0 && c < 0xdf && c != 0xd7) ? 1 : 2); }
    else if (c >= 0xa0) t |= 0x10;
    return t;
}
WAPI("kernel32.dll", BOOL, GetStringTypeW, (DWORD type, const WCHAR *s, int n, WORD *out)) {
    if (n < 0) n = wstrlen(s) + 1;
    for (int i = 0; i < n; i++) out[i] = type == 1 ? ctype1(s[i]) : 0;
    return TRUE;
}
WAPI("kernel32.dll", BOOL, GetStringTypeA, (LCID l, DWORD type, const char *s, int n, WORD *out)) {
    if (n < 0) n = strlen(s) + 1;
    for (int i = 0; i < n; i++) out[i] = type == 1 ? ctype1(cp_to_w((BYTE)s[i])) : 0;
    return TRUE;
}
static WCHAR wup(WCHAR c) { return (c >= 'a' && c <= 'z') || (c >= 0xe0 && c <= 0xfe && c != 0xf7) ? c - 32 : c; }
static WCHAR wlo(WCHAR c) { return (c >= 'A' && c <= 'Z') || (c >= 0xc0 && c <= 0xde && c != 0xd7) ? c + 32 : c; }
WAPI("kernel32.dll", int, LCMapStringW, (LCID l, DWORD flags, const WCHAR *s, int n, WCHAR *d, int dn)) {
    if (n < 0) n = wstrlen(s) + 1;
    if (!dn) return n;
    if (dn < n) return 0;
    for (int i = 0; i < n; i++) d[i] = (flags & 0x200) ? wup(s[i]) : (flags & 0x100) ? wlo(s[i]) : s[i];
    return n;
}
WAPI("kernel32.dll", int, LCMapStringA, (LCID l, DWORD flags, const char *s, int n, char *d, int dn)) {
    if (n < 0) n = strlen(s) + 1;
    if (!dn) return n;
    if (dn < n) return 0;
    for (int i = 0; i < n; i++) { WCHAR c = cp_to_w((BYTE)s[i]); c = (flags & 0x200) ? wup(c) : (flags & 0x100) ? wlo(c) : c; int b = w_to_cp(c); d[i] = b < 0 ? s[i] : b; }
    return n;
}
static int cmpw(const WCHAR *a, int an, const WCHAR *b, int bn, DWORD flags) {
    for (int i = 0;; i++) {
        if (i >= an || i >= bn) return an < bn ? 1 : an > bn ? 3 : 2;
        WCHAR x = a[i], y = b[i];
        if (flags & 1) { x = wlo(x); y = wlo(y); }
        if (x != y) return x < y ? 1 : 3;
    }
}
WAPI("kernel32.dll", int, CompareStringW, (LCID l, DWORD flags, const WCHAR *a, int an, const WCHAR *b, int bn)) {
    if (an < 0) an = wstrlen(a); if (bn < 0) bn = wstrlen(b);
    return cmpw(a, an, b, bn, flags);
}
WAPI("kernel32.dll", int, CompareStringA, (LCID l, DWORD flags, const char *a, int an, const char *b, int bn)) {
    if (an < 0) an = strlen(a); if (bn < 0) bn = strlen(b);
    WCHAR *wa = alloca(2 * (an + 1)), *wb = alloca(2 * (bn + 1));
    mb_to_wide(a, an, wa, an); mb_to_wide(b, bn, wb, bn);
    return cmpw(wa, an, wb, bn, flags);
}
WAPI("kernel32.dll", int, lstrlenA, (const char *s)) { return s ? strlen(s) : 0; }
WAPI("kernel32.dll", char *, lstrcpyA, (char *d, const char *s)) { return strcpy(d, s); }
WAPI("kernel32.dll", char *, lstrcpynA, (char *d, const char *s, int n)) { if (n <= 0) return d; strncpy(d, s, n - 1); d[n - 1] = 0; return d; }
WAPI("kernel32.dll", char *, lstrcatA, (char *d, const char *s)) { return strcat(d, s); }
WAPI("kernel32.dll", int, lstrcmpA, (const char *a, const char *b)) { int r = strcmp(a, b); return r < 0 ? -1 : r > 0; }
WAPI("kernel32.dll", int, MulDiv, (int a, int b, int c)) { if (!c) return -1; int64_t r = (int64_t)a * b; return (int)((r + (r >= 0 ? c / 2 : -c / 2)) / c); }

/* ======================= environment / process info ======================= */
static char *g_cmdline;
WAPI("kernel32.dll", char *, GetCommandLineA, (void)) {
    if (!g_cmdline) { g_cmdline = malloc(1024); snprintf(g_cmdline, 1024, "\"C:\\Game\\%s\"%s", g_exe_name, g_cmdline_args); }
    return g_cmdline;
}
WAPI("kernel32.dll", DWORD, GetVersion, (void)) { return 0x0A280105; } /* XP 5.1.2600 */
WAPI("kernel32.dll", BOOL, GetVersionExA, (DWORD *vi)) {
    DWORD sz = vi[0]; memset(vi + 1, 0, sz - 4);
    vi[1] = 5; vi[2] = 1; vi[3] = 2600; vi[4] = 2; strcpy((char *)(vi + 5), "Service Pack 3");
    return TRUE;
}
WAPI("kernel32.dll", void, GetStartupInfoA, (DWORD *si)) { memset(si, 0, 68); si[0] = 68; }
static const char g_env[] = "PATH=C:\\Windows\0WINDIR=C:\\Windows\0\0";
WAPI("kernel32.dll", char *, GetEnvironmentStrings, (void)) { char *e = malloc(sizeof g_env); memcpy(e, g_env, sizeof g_env); return e; }
WAPI("kernel32.dll", WCHAR *, GetEnvironmentStringsW, (void)) { WCHAR *e = malloc(sizeof g_env * 2); mb_to_wide(g_env, sizeof g_env, e, sizeof g_env); return e; }
WAPI("kernel32.dll", BOOL, FreeEnvironmentStringsA, (char *p)) { free(p); return TRUE; }
WAPI("kernel32.dll", BOOL, FreeEnvironmentStringsW, (WCHAR *p)) { free(p); return TRUE; }
WAPI("kernel32.dll", BOOL, SetEnvironmentVariableA, (const char *n, const char *v)) { return TRUE; }
WAPI("kernel32.dll", UINT, SetHandleCount, (UINT n)) { return n; }
#define STDH(n) ((HANDLE)(uintptr_t)(0x10 + (n)))
WAPI("kernel32.dll", HANDLE, GetStdHandle, (DWORD n)) { return n >= (DWORD)-12 ? STDH((DWORD)-10 - n) : INVALID_HANDLE_VALUE; }
WAPI("kernel32.dll", BOOL, SetStdHandle, (DWORD n, HANDLE h)) { return TRUE; }
WAPI("kernel32.dll", DWORD, GetFileType, (HANDLE h)) { if ((uintptr_t)h >= 0x10 && (uintptr_t)h <= 0x12) return 2; return handle_get(h, H_FILE) ? 1 : 0; }

/* ======================= modules ======================= */
static const char *g_fake_modules[] = { NULL, "kernel32.dll", "user32.dll", "gdi32.dll", "advapi32.dll", "ole32.dll", "oleaut32.dll", "winmm.dll", "msacm32.dll", "dinput.dll", "comdlg32.dll", "ddraw.dll", "dsound.dll", "ntdll.dll" };
#define NFAKE (int)(sizeof g_fake_modules / sizeof *g_fake_modules)
#define FAKEMOD(i) ((HMODULE)(uintptr_t)(0x7f000000 + (i) * 0x10000))
static int fake_module_index(const char *name) {
    const char *base = strrchr(name, '\\'); base = base ? base + 1 : name;
    for (int i = 1; i < NFAKE; i++) {
        size_t n = strlen(g_fake_modules[i]) - 4;
        if (!strcasecmp(base, g_fake_modules[i]) || (strlen(base) == n && !strncasecmp(base, g_fake_modules[i], n))) return i;
    }
    return 0;
}
WAPI("kernel32.dll", HMODULE, GetModuleHandleA, (const char *name)) {
    if (!name) return (HMODULE)g_image;
    int i = fake_module_index(name);
    if (!i) { TRACE("GetModuleHandleA(%s) -> NULL", name); return NULL; }
    return FAKEMOD(i);
}
WAPI("kernel32.dll", HMODULE, LoadLibraryA, (const char *name)) {
    int i = fake_module_index(name);
    ylog("LoadLibraryA(%s) -> %s", name, i ? "builtin" : "not available");
    if (!i) { set_last_error(126); return NULL; }
    return FAKEMOD(i);
}
WAPI("kernel32.dll", BOOL, FreeLibrary, (HMODULE h)) { return TRUE; }
WAPI("kernel32.dll", void *, GetProcAddress, (HMODULE h, const char *name)) {
    uintptr_t v = (uintptr_t)h;
    if ((uintptr_t)name < 0x10000) { ylog("GetProcAddress by ordinal %u", (unsigned)(uintptr_t)name); return NULL; }
    if (v >= 0x7f000000 && (v - 0x7f000000) / 0x10000 < (uintptr_t)NFAKE) {
        void *fn = win_find_export(g_fake_modules[(v - 0x7f000000) / 0x10000], name);
        ylog("GetProcAddress(%s, %s) -> %s", g_fake_modules[(v - 0x7f000000) / 0x10000], name, fn ? "ok" : "missing");
        return fn ? (void *)thunk_of(fn, name) : NULL;
    }
    ylog("GetProcAddress(%p, %s) -> NULL", h, name);
    return NULL;
}
WAPI("kernel32.dll", DWORD, GetModuleFileNameA, (HMODULE h, char *buf, DWORD n)) {
    char tmp[300]; snprintf(tmp, sizeof tmp, "C:\\Game\\%s", g_exe_name);
    strncpy(buf, tmp, n); if (n) buf[n - 1] = 0;
    return strlen(buf);
}
/* Resource lookup (names are either ints or ANSI strings, as in FindResourceA). */
static void *res_find_entry(uint8_t *root, uint8_t *dir, const char *key) {
    uint16_t nnamed = *(uint16_t *)(dir + 12), nid = *(uint16_t *)(dir + 14);
    uint32_t *ent = (uint32_t *)(dir + 16);
    for (int i = 0; i < nnamed + nid; i++, ent += 2) {
        int match;
        if ((uintptr_t)key < 0x10000) match = !(ent[0] & 0x80000000) && ent[0] == (uintptr_t)key;
        else {
            if (!(ent[0] & 0x80000000)) continue;
            uint16_t *s = (uint16_t *)(root + (ent[0] & 0x7fffffff)); int len = s[0];
            match = (int)strlen(key) == len;
            for (int k = 0; match && k < len; k++) match = wup(s[1 + k]) == wup((BYTE)key[k]);
        }
        if (match) return root + (ent[1] & 0x7fffffff);
    }
    return NULL;
}
WAPI("kernel32.dll", HRSRC, FindResourceA, (HMODULE h, const char *name, const char *type)) {
    uint8_t *root = pe_resource_root(); if (!root) return NULL;
    if ((uintptr_t)name >= 0x10000 && name[0] == '#') name = (const char *)(uintptr_t)atoi(name + 1);
    if ((uintptr_t)type >= 0x10000 && type[0] == '#') type = (const char *)(uintptr_t)atoi(type + 1);
    uint8_t *d1 = res_find_entry(root, root, type); if (!d1) return NULL;
    uint8_t *d2 = res_find_entry(root, d1, name); if (!d2) return NULL;
    uint32_t *first = (uint32_t *)(d2 + 16); /* first language */
    return root + (first[1] & 0x7fffffff);
}

/* ======================= time ======================= */
WAPI("kernel32.dll", DWORD, GetTickCount, (void)) { if (g_det) det_time_query(); return now_ms(); }
WAPI("kernel32.dll", void, Sleep, (DWORD ms)) {
    if (g_det) { if (ms) det_sleep(ms); else det_yield(); return; }
    if (ms == 0) { sched_yield(); return; }
    struct timespec t = { ms / 1000, (ms % 1000) * 1000000L }; nanosleep(&t, NULL);
}
static void fill_systemtime(WORD *st, int local) {
    struct timespec ts; clock_gettime(CLOCK_REALTIME, &ts);
    if (g_det) { ts.tv_sec = 1086091200 + now_ms() / 1000; ts.tv_nsec = (now_ms() % 1000) * 1000000L; local = 0; } /* 2004-06-01 12:00 */
    struct tm tm; if (local) localtime_r(&ts.tv_sec, &tm); else gmtime_r(&ts.tv_sec, &tm);
    st[0] = tm.tm_year + 1900; st[1] = tm.tm_mon + 1; st[2] = tm.tm_wday; st[3] = tm.tm_mday;
    st[4] = tm.tm_hour; st[5] = tm.tm_min; st[6] = tm.tm_sec; st[7] = ts.tv_nsec / 1000000;
}
WAPI("kernel32.dll", void, GetLocalTime, (WORD *st)) { fill_systemtime(st, 1); }
WAPI("kernel32.dll", void, GetSystemTime, (WORD *st)) { fill_systemtime(st, 0); }
WAPI("kernel32.dll", DWORD, GetTimeZoneInformation, (BYTE *tzi)) { memset(tzi, 0, 172); return 0; }

/* ======================= files ======================= */
/* Map a Windows path to a host path, resolving each component case-insensitively. */
int path_to_host(const char *wp, char *out, size_t outsz, int for_create) {
    char tmp[1024]; size_t j;
    const char *p = wp;
    const char *base = g_game_dir; char sandbox[1100];
    if (isalpha((BYTE)p[0]) && p[1] == ':') {
        p += 2;
        if (!strncasecmp(p, "\\Game\\", 6) || !strncasecmp(p, "/Game/", 6)) p += 6;
        else if (!strcasecmp(p, "\\Game") || !strcasecmp(p, "/Game")) p += 5;
        else { snprintf(sandbox, sizeof sandbox, "%s/_drive_c", g_game_dir); base = sandbox; }
    }
    j = snprintf(tmp, sizeof tmp, "%s/", base);
    for (; *p && j < sizeof tmp - 2; p++) {
        char c = *p == '\\' ? '/' : *p;
        if (c == '/' && tmp[j - 1] == '/') continue;
        tmp[j++] = c;
    }
    if (j > 1 && tmp[j - 1] == '/') j--;
    tmp[j] = 0;
    /* resolve components case-insensitively */
    char res[1024]; size_t rl = 0; res[0] = 0;
    char *save, *comp = strtok_r(tmp, "/", &save);
    int missing = 0;
    while (comp) {
        if (!strcmp(comp, ".")) { comp = strtok_r(NULL, "/", &save); continue; }
        char cand[1024];
        snprintf(cand, sizeof cand, "%s/%s", res, comp);
        struct stat st;
        if (!missing && stat(cand, &st) != 0 && strcmp(comp, "..")) {
            DIR *d = opendir(rl ? res : "/");
            struct dirent *de; int found = 0;
            while (d && (de = readdir(d))) if (!strcasecmp(de->d_name, comp)) { snprintf(cand, sizeof cand, "%s/%s", res, de->d_name); found = 1; break; }
            if (d) closedir(d);
            if (!found) missing = 1;
        }
        rl = snprintf(res, sizeof res, "%s", cand);
        comp = strtok_r(NULL, "/", &save);
    }
    if (!rl) strcpy(res, "/");
    snprintf(out, outsz, "%s", res);
    return missing ? -1 : 0;
}
/* Create the missing parent folders of a host path. Everything path_to_host returns lives below the
 * game folder, so this plays the role of the Windows installer that pre-created the save folder. */
static void make_parent_dirs(const char *hostpath) {
    char tmp[1024]; snprintf(tmp, sizeof tmp, "%s", hostpath);
    size_t base = strlen(g_game_dir);
    if (strncmp(tmp, g_game_dir, base)) return;
    for (char *p = tmp + base + 1; *p; p++) if (*p == '/') { *p = 0; mkdir(tmp, 0755); *p = '/'; }
}
WAPI("kernel32.dll", HANDLE, CreateFileA, (const char *name, DWORD access, DWORD share, void *sa, DWORD disp, DWORD flags, HANDLE tmpl)) {
    char hp[1024];
    path_to_host(name, hp, sizeof hp, disp != 3 && disp != 5);
    int o = (access & 0x40000000) ? ((access & 0x80000000) ? O_RDWR : O_WRONLY) : O_RDONLY;
    switch (disp) { case 1: o |= O_CREAT | O_EXCL; break; case 2: o |= O_CREAT | O_TRUNC; break; case 4: o |= O_CREAT; break; case 5: o |= O_TRUNC; break; }
    int fd = open(hp, o, 0644);
    if (fd < 0 && (o & O_CREAT) && errno == ENOENT) { make_parent_dirs(hp); fd = open(hp, o, 0644); }
    TRACE("CreateFileA(%s) -> %s fd=%d", name, hp, fd);
    if (fd < 0) { set_last_error(errno == ENOENT ? 2 : errno == EEXIST ? 80 : 5); return INVALID_HANDLE_VALUE; }
    struct stat st; fstat(fd, &st);
    if (S_ISDIR(st.st_mode)) { close(fd); set_last_error(5); return INVALID_HANDLE_VALUE; }
    set_last_error((disp == 2 || disp == 4) && st.st_size ? 183 : 0);
    return handle_new(H_FILE, (void *)(intptr_t)fd);
}
static int fd_of(HANDLE h) {
    uintptr_t v = (uintptr_t)h; if (v >= 0x10 && v <= 0x12) return v - 0x10;
    struct hobj *o = handle_get(h, H_FILE); return o ? (int)(intptr_t)o->data : -1;
}
WAPI("kernel32.dll", BOOL, ReadFile, (HANDLE h, void *buf, DWORD n, DWORD *got, void *ov)) {
    int fd = fd_of(h); if (fd < 0) return FALSE;
    size_t tot = 0; while (tot < n) { ssize_t r = read(fd, (char *)buf + tot, n - tot); if (r <= 0) break; tot += r; }
    if (got) *got = tot; return TRUE;
}
WAPI("kernel32.dll", BOOL, WriteFile, (HANDLE h, const void *buf, DWORD n, DWORD *put, void *ov)) {
    int fd = fd_of(h); if (fd < 0) return FALSE;
    if (fd == 1 || fd == 2) { fwrite(buf, 1, n, stderr); if (put) *put = n; return TRUE; }
    ssize_t r = write(fd, buf, n); if (put) *put = r > 0 ? r : 0; return r >= 0;
}
WAPI("kernel32.dll", DWORD, SetFilePointer, (HANDLE h, LONG dist, LONG *high, DWORD method)) {
    int fd = fd_of(h); if (fd < 0) return 0xFFFFFFFF;
    off_t off = high ? (((off_t)*high) << 32) | (uint32_t)dist : dist;
    off_t r = lseek(fd, off, method == 0 ? SEEK_SET : method == 1 ? SEEK_CUR : SEEK_END);
    if (r < 0) { set_last_error(131); return 0xFFFFFFFF; }
    if (high) *high = r >> 32;
    return (DWORD)r;
}
WAPI("kernel32.dll", DWORD, GetFileSize, (HANDLE h, DWORD *high)) {
    int fd = fd_of(h); struct stat st; if (fd < 0 || fstat(fd, &st)) return 0xFFFFFFFF;
    if (high) *high = (uint64_t)st.st_size >> 32;
    return (DWORD)st.st_size;
}
WAPI("kernel32.dll", BOOL, SetEndOfFile, (HANDLE h)) { int fd = fd_of(h); return ftruncate(fd, lseek(fd, 0, SEEK_CUR)) == 0; }
WAPI("kernel32.dll", BOOL, FlushFileBuffers, (HANDLE h)) { return TRUE; }
WAPI("kernel32.dll", BOOL, DeleteFileA, (const char *name)) { char hp[1024]; path_to_host(name, hp, sizeof hp, 0); return unlink(hp) == 0; }
WAPI("kernel32.dll", BOOL, CreateDirectoryA, (const char *name, void *sa)) {
    char hp[1024]; path_to_host(name, hp, sizeof hp, 1);
    make_parent_dirs(hp);
    int r = mkdir(hp, 0755);
    TRACE("CreateDirectoryA(%s) -> %s %s", name, hp, r == 0 ? "created" : errno == EEXIST ? "exists" : "FAILED");
    if (r == 0) return TRUE;
    set_last_error(errno == EEXIST ? 183 : 3); return FALSE;
}
WAPI("kernel32.dll", DWORD, GetCurrentDirectoryA, (DWORD n, char *buf)) { const char *d = "C:\\Game"; if (n < 8) return 8; strcpy(buf, d); return 7; }
WAPI("kernel32.dll", DWORD, GetTempPathA, (DWORD n, char *buf)) {
    char hp[1024]; snprintf(hp, sizeof hp, "%s/_drive_c", g_game_dir); mkdir(hp, 0755);
    strncat(hp, "/Temp", sizeof hp - strlen(hp) - 1); mkdir(hp, 0755);
    const char *d = "C:\\Temp\\"; if (n < 9) return 9; strcpy(buf, d); return 8;
}
WAPI("kernel32.dll", UINT, GetTempFileNameA, (const char *path, const char *prefix, UINT unique, char *out)) {
    static unsigned ctr = 1; unsigned u = unique ? unique : ctr++;
    sprintf(out, "%s%s%.3s%04X.tmp", path, path[strlen(path) - 1] == '\\' ? "" : "\\", prefix, u & 0xffff);
    if (!unique) { HANDLE h = w_CreateFileA(out, 0x40000000, 0, NULL, 2, 0, NULL); if (h != INVALID_HANDLE_VALUE) w_CloseHandle(h); }
    return u;
}
/* FindFirstFile: we snapshot the matching names of a directory, sorted like NTFS lists them
 * (readdir order depends on the host filesystem). */
struct find { char dir[1024]; char pat[256]; char (*names)[256]; int n, pos; };
static int name_cmp(const void *a, const void *b) { return strcasecmp(a, b); }
/* search state holds host paths, so it lives in the host heap, not the hashed game heap */
static void find_free(void *p) { struct find *f = p; (free)(f->names); (free)(f); }
static int find_snapshot(struct find *f) {
    DIR *d = opendir(f->dir); if (!d) return 0;
    struct dirent *de; int cap = 0;
    while ((de = readdir(d))) {
        if (fnmatch(f->pat, de->d_name, FNM_CASEFOLD)) continue;
        if (f->n == cap) { cap = cap ? cap * 2 : 64; f->names = (realloc)(f->names, cap * sizeof *f->names); }
        snprintf(f->names[f->n++], 256, "%s", de->d_name);
    }
    closedir(d);
    qsort(f->names, f->n, sizeof *f->names, name_cmp);
    return 1;
}
static int find_next(struct find *f, BYTE *data) {
    while (f->pos < f->n) {
        const char *name = f->names[f->pos++];
        char full[1400]; snprintf(full, sizeof full, "%s/%s", f->dir, name);
        struct stat st; if (stat(full, &st)) continue;
        memset(data, 0, 320);
        *(DWORD *)data = S_ISDIR(st.st_mode) ? 0x10 : 0x80;
        *(DWORD *)(data + 32) = (DWORD)st.st_size; /* nFileSizeLow at offset 32 */
        strncpy((char *)data + 44, name, 259);
        return 1;
    }
    return 0;
}
WAPI("kernel32.dll", HANDLE, FindFirstFileA, (const char *spec, BYTE *data)) {
    char hp[1024]; path_to_host(spec, hp, sizeof hp, 1);
    char *slash = strrchr(hp, '/');
    struct find *f = (calloc)(1, sizeof *f);
    *slash = 0; strcpy(f->dir, hp[0] ? hp : "/");
    /* the pattern component came from the Windows path, keep its original case */
    const char *wpat = spec + strlen(spec); while (wpat > spec && wpat[-1] != '\\' && wpat[-1] != '/') wpat--;
    strncpy(f->pat, wpat, sizeof f->pat - 1);
    if (!strcmp(f->pat, "*.*")) strcpy(f->pat, "*");
    TRACE("FindFirstFileA(%s) dir=%s pat=%s", spec, f->dir, f->pat);
    if (!find_snapshot(f) || !find_next(f, data)) { find_free(f); set_last_error(2); return INVALID_HANDLE_VALUE; }
    return handle_new(H_FIND, f);
}
WAPI("kernel32.dll", BOOL, FindNextFileA, (HANDLE h, BYTE *data)) {
    struct hobj *o = handle_get(h, H_FIND); if (!o) return FALSE;
    if (find_next(o->data, data)) return TRUE;
    set_last_error(18); return FALSE;
}
WAPI("kernel32.dll", BOOL, FindClose, (HANDLE h)) {
    struct hobj *o = handle_get(h, H_FIND); if (!o) return FALSE;
    find_free(o->data); handle_free(h); return TRUE;
}

/* ======================= structured exception handling ======================= */
typedef struct EXCEPTION_RECORD { DWORD code, flags; struct EXCEPTION_RECORD *rec; void *addr; DWORD nparams; uintptr_t info[15]; } EXCEPTION_RECORD;
typedef struct EXREG { struct EXREG *next; void *handler; } EXREG;
typedef int (CDECL *seh_handler)(EXCEPTION_RECORD *, EXREG *, void *ctx, void *dispatcher);
static void *g_unhandled_filter;
WAPI("kernel32.dll", void *, SetUnhandledExceptionFilter, (void *f)) { void *o = g_unhandled_filter; g_unhandled_filter = f; return o; }
WAPI("kernel32.dll", LONG, UnhandledExceptionFilter, (void *ptrs)) { return 1; }

/* what handlers get pointers to lives in the game heap, one set per thread, since handlers may keep them */
struct seh_bufs { EXCEPTION_RECORD rec; void *dc; uint8_t ctx[0x2cc]; };
static _Thread_local struct seh_bufs *t_seh;
static struct seh_bufs *seh_bufs(void) { if (!t_seh) t_seh = calloc(1, sizeof *t_seh); return t_seh; }
static void seh_dispatch(EXCEPTION_RECORD *in) {
    struct seh_bufs *b = seh_bufs(); EXCEPTION_RECORD *rec = &b->rec;
    *rec = *in; b->dc = NULL;
    uint8_t *ctxbuf = b->ctx; void **dcp = &b->dc;
    for (EXREG *r = cur_teb()->seh; r && r != (EXREG *)-1; r = r->next) {
        int disp = GCALL(CONV_CDECL, r->handler, rec, r, ctxbuf, dcp);
        if (disp == 0) return; /* ExceptionContinueExecution */
    }
    yfatal("unhandled exception %08x at %p (info %08x %08x %08x)", rec->code, rec->addr,
           (unsigned)rec->info[0], (unsigned)rec->info[1], (unsigned)rec->info[2]);
}
WAPI("kernel32.dll", void, RaiseException, (DWORD code, DWORD flags, DWORD n, const uintptr_t *args)) {
    EXCEPTION_RECORD rec = { code, flags & 1, NULL, (void *)0x7c812afb /* kernel32!RaiseException on XP */, n > 15 ? 15 : n };
    for (DWORD i = 0; i < rec.nparams; i++) rec.info[i] = args[i];
    TRACE("RaiseException %08x from %p", code, rec.addr);
    seh_dispatch(&rec);
}
WAPI("ntdll.dll", void, RtlUnwind, (EXREG *target, void *ip, EXCEPTION_RECORD *rec, void *retval)) {
    struct seh_bufs *b = seh_bufs();
    if (!rec) { rec = &b->rec; memset(rec, 0, sizeof *rec); rec->code = 0xC0000027; rec->addr = ip; }
    rec->flags |= target ? 2 : 6; /* UNWINDING | (EXIT_UNWIND if no target) */
    uint8_t *ctxbuf = b->ctx; void **dcp = &b->dc; b->dc = NULL;
    EXREG *r = cur_teb()->seh;
    while (r && r != (EXREG *)-1 && r != target) {
        GCALL(CONV_CDECL, r->handler, rec, r, ctxbuf, dcp);
        r = r->next;
        cur_teb()->seh = r;
    }
}
/* kernel32 also exports RtlUnwind (forwarded to ntdll) */
static const struct win_export __exp_k32_RtlUnwind __attribute__((used, section("win_exports"), aligned(4))) = { "kernel32.dll", "RtlUnwind", (void *)w_RtlUnwind };
