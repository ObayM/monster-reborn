/* PE loader: maps the original game exe at its fixed base, wires its imports to our shims,
 * sets up a Windows-style TEB in %fs and jumps to the CRT entry point. */
#define _GNU_SOURCE
#include "win.h"
#include <stdarg.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <asm/ldt.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <ucontext.h>
#include <time.h>
#include <strings.h>

int g_trace;
char g_game_dir[1024];
char g_exe_name[256] = "Yugi Reborn - Normal.exe";
char g_cmdline_args[512] = "";
static int g_fs_entry = -1;
static BYTE g_peb[0x1000];
uint8_t *g_image;            /* = 0x400000 */
uint32_t g_image_size;

void ylog(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    fprintf(stderr, "[%6u] ", now_ms());
    vfprintf(stderr, fmt, ap);
    fputc('\n', stderr);
    va_end(ap);
}
_Noreturn void yfatal(const char *fmt, ...) {
    va_list ap; va_start(ap, fmt);
    fprintf(stderr, "FATAL: "); vfprintf(stderr, fmt, ap); fputc('\n', stderr);
    va_end(ap);
    fflush(stderr);
    det_trace_flush();
    _exit(70);
}

uint32_t now_ms(void) {
    if (g_det) return det_now_ms();
    static struct timespec t0; struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    if (!t0.tv_sec) t0 = t;
    return (uint32_t)((t.tv_sec - t0.tv_sec) * 1000 + (t.tv_nsec - t0.tv_nsec) / 1000000) + 1000;
}

/* ---------------- export registry ---------------- */
extern const struct win_export __start_win_exports[], __stop_win_exports[];
void *win_find_export(const char *dll, const char *name) {
    for (const struct win_export *e = __start_win_exports; e < __stop_win_exports; e++)
        if (!strcasecmp(e->dll, dll) && !strcmp(e->name, name)) return e->fn;
    return NULL;
}

/* ---------------- runtime-generated stubs ---------------- */
static uint8_t *g_stubmem; static size_t g_stubpos;
static uint8_t *stub_alloc(size_t n) {
    if (!g_stubmem) g_stubmem = ymalloc_aligned(1 << 20, 4096);
    uint8_t *p = g_stubmem + g_stubpos; g_stubpos += (n + 15) & ~15; return p;
}
static void emit32(uint8_t **p, uint32_t v) { memcpy(*p, &v, 4); *p += 4; }
static void emit_rel(uint8_t **p, void *target) { emit32(p, (uint32_t)target - (uint32_t)(*p + 4)); }

static _Noreturn void CDECL unimplemented(const char *name) {
    yfatal("unimplemented API called: %s (return address %p)", name, __builtin_return_address(0));
}
static void CDECL trace_call(const char *name, uint32_t *regs) {
    /* regs = pushad frame; esp at pushad time + 8 holds the caller's return address */
    ylog("call %s from 0x%08x", name, regs[8]);
}
void *make_unimpl_stub(const char *name) {
    uint8_t *s = stub_alloc(16), *p = s;
    *p++ = 0x68; emit32(&p, (uint32_t)name);      /* push name */
    *p++ = 0xe8; emit_rel(&p, (void *)unimplemented); /* call unimplemented */
    return s;
}
void *make_trace_stub(const char *name, void *real) {
    uint8_t *s = stub_alloc(32), *p = s;
    *p++ = 0x60;                                   /* pushad */
    *p++ = 0x54;                                   /* push esp (regs) */
    *p++ = 0x68; emit32(&p, (uint32_t)name);       /* push name */
    *p++ = 0xe8; emit_rel(&p, (void *)trace_call); /* call trace_call */
    *p++ = 0x83; *p++ = 0xc4; *p++ = 0x08;         /* add esp, 8 */
    *p++ = 0x61;                                   /* popad */
    *p++ = 0xe9; emit_rel(&p, real);               /* jmp real */
    return s;
}

/* ---------------- TEB / fs ---------------- */
TEB *teb_create_for_current_thread(void *stack_lo, void *stack_hi, int det_idx) {
    TEB *t = ycalloc(1, sizeof(TEB));
    t->seh = (void *)-1; t->self = t; t->peb = g_peb;
    t->stack_base = stack_hi; t->stack_limit = stack_lo;
    if (g_det) { t->pid = DET_PID; t->tid = DET_TID(det_idx); }
    else { t->pid = getpid(); t->tid = syscall(SYS_gettid); }
    struct user_desc ud = {0};
    ud.entry_number = g_fs_entry; ud.base_addr = (uint32_t)t; ud.limit = sizeof(TEB) - 1;
    ud.seg_32bit = 1; ud.useable = 1;
    if (syscall(SYS_set_thread_area, &ud) != 0) yfatal("set_thread_area failed");
    g_fs_entry = ud.entry_number;
    uint16_t sel = (ud.entry_number << 3) | 3;
    __asm__ volatile("movw %0, %%fs" :: "r"(sel));
    return t;
}
void set_last_error(DWORD e) { cur_teb()->last_error = e; }

/* ---------------- crash reporting ---------------- */
static void crash_handler(int sig, siginfo_t *si, void *uc_) {
    ucontext_t *uc = uc_;
    greg_t *r = uc->uc_mcontext.gregs;
    fprintf(stderr, "\nCRASH: signal %d at eip=%08x addr=%p\n eax=%08x ebx=%08x ecx=%08x edx=%08x esi=%08x edi=%08x ebp=%08x esp=%08x\n",
            sig, r[REG_EIP], si->si_addr, r[REG_EAX], r[REG_EBX], r[REG_ECX], r[REG_EDX], r[REG_ESI], r[REG_EDI], r[REG_EBP], r[REG_ESP]);
    uint32_t *sp = (uint32_t *)r[REG_ESP];
    fprintf(stderr, " stack:");
    for (int i = 0; i < 24; i++) fprintf(stderr, "%s%08x", i % 8 ? " " : "\n  ", sp[i]);
    fprintf(stderr, "\n game-code return addresses on stack:");
    for (int i = 0, n = 0; i < 4096 && n < 16; i++)
        if (sp[i] >= 0x401000 && sp[i] < 0x5da000) { fprintf(stderr, " %08x", sp[i]); n++; }
    fputc('\n', stderr);
    det_trace_flush();
    _exit(71);
}

/* ---------------- PE loading ---------------- */
#pragma pack(push, 1)
typedef struct { WORD magic; BYTE pad[58]; LONG lfanew; } DOS_HDR;
typedef struct { DWORD rva, size; } DATA_DIR;
typedef struct {
    DWORD sig; WORD machine, nsec; DWORD ts, symptr, nsym; WORD optsz, chars;
    WORD omagic; BYTE lmaj, lmin; DWORD codesz, idatasz, udatasz, entry, codebase, database, imagebase, secalign, filealign;
    WORD osmaj, osmin, imgmaj, imgmin, ssmaj, ssmin; DWORD w32ver, imagesize, hdrsize, csum; WORD subsys, dllchars;
    DWORD stackres, stackcommit, heapres, heapcommit, loaderflags, ndirs; DATA_DIR dirs[16];
} NT_HDR;
typedef struct { char name[8]; DWORD vsize, va, rawsize, rawptr, relocptr, lineptr; WORD nreloc, nline; DWORD chars; } SEC_HDR;
typedef struct { DWORD oft, ts, fwd, name, ft; } IMP_DESC;
#pragma pack(pop)

static uint32_t g_entry;
static void load_pe(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) yfatal("cannot open %s", path);
    fseek(f, 0, SEEK_END); long fsz = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *file = malloc(fsz);
    if (fread(file, 1, fsz, f) != (size_t)fsz) yfatal("short read");
    fclose(f);
    DOS_HDR *dos = (DOS_HDR *)file;
    NT_HDR *nt = (NT_HDR *)(file + dos->lfanew);
    if (dos->magic != 0x5a4d || nt->sig != 0x4550 || nt->machine != 0x14c) yfatal("not a 32-bit PE");
    g_image_size = nt->imagesize;
    g_image = mmap((void *)nt->imagebase, g_image_size, PROT_READ | PROT_WRITE | PROT_EXEC,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (g_image != (void *)nt->imagebase) yfatal("cannot map image at %08x", nt->imagebase);
    memcpy(g_image, file, nt->hdrsize);
    SEC_HDR *sec = (SEC_HDR *)((uint8_t *)&nt->omagic + nt->optsz);
    for (int i = 0; i < nt->nsec; i++) {
        memcpy(g_image + sec[i].va, file + sec[i].rawptr, sec[i].rawsize < sec[i].vsize || !sec[i].vsize ? sec[i].rawsize : sec[i].vsize);
        if (sec[i].chars & 0x80000000) det_trace_add_data(g_image + sec[i].va, sec[i].vsize ? sec[i].vsize : sec[i].rawsize);
    }
    free(file);
    nt = (NT_HDR *)(g_image + ((DOS_HDR *)g_image)->lfanew); /* headers now live in the mapped image */
    /* imports */
    int missing = 0, total = 0;
    for (IMP_DESC *d = (IMP_DESC *)(g_image + nt->dirs[1].rva); d->name; d++) {
        const char *dll = (const char *)(g_image + d->name);
        uint32_t *thunk = (uint32_t *)(g_image + (d->oft ? d->oft : d->ft));
        uint32_t *iat = (uint32_t *)(g_image + d->ft);
        for (; *thunk; thunk++, iat++) {
            const char *name = (const char *)(g_image + *thunk + 2);
            if (*thunk & 0x80000000) name = (!strcasecmp(dll, "oleaut32.dll") && (*thunk & 0xffff) == 418) ? "OleLoadPicture" : "ordinal";
            void *fn = win_find_export(dll, name);
            total++;
            if (!fn) { missing++; TRACE("missing import %s!%s", dll, name); fn = make_unimpl_stub(name); }
            else if (g_trace > 1) fn = make_trace_stub(name, fn);
            *iat = (uint32_t)fn;
        }
    }
    ylog("loaded %s: %d imports, %d not yet implemented", path, total, missing);
    g_entry = nt->imagebase + nt->entry;
}

/* resources: used by FindResourceA */
void *pe_resource_root(void) {
    NT_HDR *nt = (NT_HDR *)(g_image + ((DOS_HDR *)g_image)->lfanew);
    return nt->dirs[2].rva ? g_image + nt->dirs[2].rva : NULL;
}

__attribute__((noreturn, used)) static void entry_returned(void) { ylog("entry point returned"); det_trace_flush(); fflush(NULL); _exit(0); }

int main(int argc, char **argv) {
    const char *tr = getenv("YGO_TRACE");
    g_trace = tr ? atoi(tr) : 0;
    if (argc < 2) { fprintf(stderr, "usage: %s <game-dir> [exe-name] [-- game args]\n", argv[0]); return 2; }
    { char rp[4096]; if (!realpath(argv[1], rp)) yfatal("bad game dir %s", argv[1]); snprintf(g_game_dir, sizeof g_game_dir, "%s", rp); }
    if (argc > 2 && argv[2][0] != '-') strncpy(g_exe_name, argv[2], sizeof g_exe_name - 1);
    for (int i = 2; i < argc; i++)
        if (!strcmp(argv[i], "--")) for (int j = i + 1; j < argc; j++) {
            strncat(g_cmdline_args, " ", sizeof g_cmdline_args - strlen(g_cmdline_args) - 1);
            strncat(g_cmdline_args, argv[j], sizeof g_cmdline_args - strlen(g_cmdline_args) - 1);
        }
    if (chdir(g_game_dir)) yfatal("chdir");
    now_ms();
    struct sigaction sa = {0};
    sa.sa_sigaction = crash_handler; sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    static uint8_t altstack[65536];
    stack_t ss = { .ss_sp = altstack, .ss_size = sizeof altstack };
    sigaltstack(&ss, NULL);
    sigaction(SIGSEGV, &sa, NULL); sigaction(SIGILL, &sa, NULL); sigaction(SIGFPE, &sa, NULL); sigaction(SIGBUS, &sa, NULL);

    if (getenv("YGO_DET") && atoi(getenv("YGO_DET"))) det_init();
    det_trace_init();
    host_init();
    load_pe(g_exe_name);
    hooks_apply();
    coverage_init();
    if (g_det) {
        /* fixed-address stack, so nothing about this process's environment leaks into game memory */
        size_t sz = 8 << 20; uint8_t *stk = ystack_alloc();
        teb_create_for_current_thread(stk, stk + sz, 0);
        { uint16_t cw = 0x27f; __asm__ volatile("fldcw %0" :: "m"(cw)); }
        ylog("deterministic mode: jumping to entry point %08x", g_entry);
        __asm__ volatile("movl %0, %%esp\n\tcall *%1\n\tcall %P2" :: "r"(stk + sz - 64), "r"(g_entry), "i"(entry_returned) : "memory");
    }
    uint8_t probe; /* main thread stack: approximate 8 MB below current frame */
    teb_create_for_current_thread((uint8_t *)&probe - (8 << 20) + 65536, (uint8_t *)&probe + 4096, 0);
    { uint16_t cw = 0x27f; __asm__ volatile("fldcw %0" :: "m"(cw)); }
    ylog("jumping to entry point %08x", g_entry);
    ((void (*)(void))g_entry)();
    ylog("entry point returned");
    return 0;
}
