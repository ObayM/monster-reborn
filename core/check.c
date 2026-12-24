/* YGO_CHECK=N: checks C versions against the original code call by call. At chosen calls of each hooked function (up to
 * N each) the process forks: the child runs the C version, the parent the original, and when both have returned
 * their memory and results are compared. The game itself only ever runs the original, so a wrong function can't
 * derail the run and one replay checks everything it reaches. Needs YGO_DET and YGO_CLEAN_STACK. */
#define _GNU_SOURCE
#include "win.h"
#include "../decomp/decomp.h"
#include "solve.h"
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/time.h>
#include <sys/uio.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#ifdef __i386__
#include <ucontext.h>
#endif
#undef calloc   /* tables stay out of the hashed game heap */
#define calloc(a, b) mmap(NULL, (a) * (b), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0)

int g_checking; static uint32_t g_step;   /* YGO_CHECK_ALL=N: every one of the first 3N calls */
#ifdef __i386__
struct fn { const struct ygo_hook *h; uint32_t orig, c, calls, next; int nargs, isvoid, checked, bad, eax, conv, import; uint32_t mask; struct cold *cold; };
static struct fn *g_fn; static int g_nfn, g_max, g_child;
struct rec { struct fn *f; uint32_t ret, esp, call; pid_t pid; int set; uint32_t eax; };
static __thread struct rec g_rec[512]; static __thread int g_nrec;
static struct { uint32_t eax, edx, esp; } g_result;   /* the child's, read by the parent */
static uint8_t *g_code, *g_code0; static uint32_t g_leave;

/* YGO_COLD=FILE: also tests functions the replay never calls. FILE (from tools/decomp/coldlist.py) has a line per function:
 * its address, then bBLOCK.. vVTABLE.. (objects to call it on), cCONSTANT.. fOFFSET/SIZE.. gGLOBAL/SIZE.. (what it looks at, to
 * vary its input) and rI/LO/HI to keep stack argument I (from 0) in LO <= x < HI, all hex. At calls of other hooked functions
 * two children call an untested one with that call's arguments, one the original and one the C version, and are compared.
 * pTARGET:AT+,AT-,AT>TO.. is a way from this function down to an untested one: branches to take, not to take and jumps to
 * redirect. A child goes that way, and TARGET is tested when it gets there, with arguments the game itself made.
 * Lines that start with "d" only have such ways, and nARGS for one that has no C version.
 * Where that leaves parts of a function unreached, explore() works out what would get it there, see solve.c. */
struct path { uint32_t target; int n, tries, hit; uint32_t *at; struct cold *to; };
struct cold {
    uint32_t addr; struct fn *f; int only, key, nb, left, nv, tries, ntries, nweak, nexp, ok, nok, bad, eax, crash, now, hang; uint32_t *b; uint8_t *hit, *b0, *state, *chit, *why;   /* .chit: ran in both before both died the same way */
    int scouted, ptr, nfl; struct flip { uint32_t at; uint8_t call, seen, dead, tried; } *fl;
    int nrd, vok, vbad, vruns; struct rd { uint32_t by; uint8_t ok, tried; } *rd;   /* the instructions that read memory, and runs with something else there */
    struct { uint32_t base; int global, n; uint32_t off[6]; } v[12];
    int nr; struct { uint32_t i, lo, hi; } r[8];
    uint32_t end; int nargs;   /* .nargs: runs in which it passed something else to a call */
    int nold, nnew; struct input *old;   /* what got it somewhere new, and how often something did */
    int nk, nf, ng, np; uint32_t k[32]; struct { uint32_t at, size; } fld[32], g[32]; struct path *p;
};
#define MAXC 8192
static struct cold *g_cold; static int g_ncold; static uint32_t g_skip, g_events; static int g_wave;
#define WAVES 6   /* moments in the duel, YGO_COLD_STEP game events apart, the first after YGO_COLD_SKIP */
#define EVENT_POST 0x5b9170
#define MAXB 4096
static uint8_t *g_hit; static struct cold *g_lvl[4]; static int g_nlvl;   /* originals running with their blocks trapped, in this child and the ones it came from */
static int g_nest, g_weak, g_tests, g_vary, g_log = 2; static struct path *g_way; static struct { uint32_t at; uint8_t b[7]; } g_undo[512]; static int g_nundo;
static uint8_t *g_arena; static uint32_t g_used;   /* shared with the children */
#define ARENA (160u << 20)
static void *shared(uint32_t n) { n = (n + 7) & ~7u; if (g_used + n > ARENA) yfatal("check: list too long"); g_used += n; return g_arena + g_used - n; }
struct obj { uint32_t v, n, at[16]; };
static struct obj g_obj[4096]; static int g_nobj;
static uint32_t g_x = 2463534242u;
static uint32_t rnd(void) { g_x ^= g_x << 13; g_x ^= g_x >> 17; g_x ^= g_x << 5; return g_x; }

/* the child gets its own file positions, and can't write to files */
static void own_files(void) {
    for (int fd = 3; fd < 256; fd++) {
        int fl = fcntl(fd, F_GETFL); if (fl < 0) continue;
        off_t at = lseek(fd, 0, SEEK_CUR); if (at < 0) continue;
        char p[32]; snprintf(p, sizeof p, "/proc/self/fd/%d", fd);
        int n = open(p, O_RDONLY); if (n < 0) continue;
        lseek(n, at, SEEK_SET); dup2(n, fd); close(n);
    }
    int n = open("/dev/null", O_WRONLY); dup2(n, 1); dup2(n, 2); close(n);
}
static pid_t split(int ms) {   /* fork, with the child ready to be compared later */
    fflush(NULL);
    int ready[2]; if (pipe(ready)) { ylog("check: no pipe"); return -1; }
    pid_t pid = fork();
    if (pid < 0) { ylog("check: cannot fork"); close(ready[0]); close(ready[1]); return -1; }
    if (!pid) {
        static const int sigs[] = { SIGSEGV, SIGILL, SIGFPE, SIGBUS, SIGTRAP, SIGABRT };
        for (size_t i = 0; i < sizeof sigs / sizeof *sigs; i++) signal(sigs[i], SIG_DFL);
        prctl(PR_SET_DUMPABLE, 0); own_files(); setitimer(ITIMER_REAL, &(struct itimerval){ .it_value = { ms / 1000, ms % 1000 * 1000 } }, NULL); signal(SIGTERM, SIG_DFL); g_child = 1; g_nrec = 0; g_nest = 0; if (!(g_x ^= getpid() * 2654435761u)) g_x = 1; det_trace_off(); det_forked();
        close(ready[0]); close(ready[1]);
    } else {   /* file positions are shared until the child has its own */
        char c; close(ready[1]);
        while (read(ready[0], &c, 1) < 0 && errno == EINTR) {}
        close(ready[0]);
    }
    return pid;
}
/* what a tested function is called with, and what's changed before or while it runs */
struct input { uint32_t arg[32], ecx, edx, esp; int n, nm, seq; struct mut m[40]; };
#define OLD 24
static void keep(struct cold *c, uint32_t esp, const struct input *I) {
    c->nnew++; if (!c->old || g_vary) return;
    struct input *o = &c->old[c->nold < OLD ? c->nold++ : rnd() % OLD]; *o = *I; o->esp = esp;
}
static uint32_t moved(uint32_t v, uint32_t from, uint32_t to) { return v - from + 0x1000 < 0x2000 ? v - from + to : v; }
static void recall(struct input *I, const struct input *o, uint32_t esp) {   /* I = o, for a stack that's at esp now */
    *I = *o; I->esp = esp; I->ecx = moved(I->ecx, o->esp, esp); I->edx = moved(I->edx, o->esp, esp);
    for (int i = 0; i < I->n; i++) I->arg[i] = moved(I->arg[i], o->esp, esp);
    for (int i = 0; i < I->nm; i++) { if (I->m[i].kind == M_MEM) I->m[i].at = moved(I->m[i].at, o->esp, esp); I->m[i].to = moved(I->m[i].to, o->esp, esp); }
}
static uint16_t g_seen[8192]; static int g_nset; static struct mut g_set[40];   /* g_set: calls to interfere with */
static int g_unfilled;   /* calls it left out that may have had to fill in one of its variables */
static uint32_t g_calls[600]; static int g_ncalls; static uint32_t g_testesp, g_skipval, g_dummy, g_skipped; static int g_scout;
static uint32_t dummy(int pops) { return g_dummy + DUMMY_SIZE * (pops < 0 ? 0 : pops > 32 ? 32 : pops); }
static struct { uint32_t call, arg, w[4]; } g_ptrs[64]; static int g_nptrs;   /* what pointers to local variables pointed to */
static int peek(pid_t pid, uint32_t at, void *to, size_t n);
static int on_stack(uint32_t v) { return (v < g_testesp + 128 && v > g_testesp - 0x40000) || v - (uint32_t)(uintptr_t)&v + 0x40000 < 0x80000; }
static void record(uint32_t what, uint32_t esp, int n) {   /* a call that isn't made */
    for (int j = 0; j < n; j++) g_unfilled |= GAME_VAR(uint32_t, esp + 4 + 4 * j) - esp < g_testesp - esp;
    uint32_t v = what; int call = g_ncalls;
    for (int j = -1; j < n && g_ncalls < 600; j++) {
        if (j >= 0) v = GAME_VAR(uint32_t, esp + 4 + 4 * j);
        g_calls[g_ncalls++] = on_stack(v) ? 1 : v; if (j < 0 || !on_stack(v) || g_nptrs == 64) continue;
        g_ptrs[g_nptrs].call = call; g_ptrs[g_nptrs].arg = j; memset(g_ptrs[g_nptrs].w, 0, 16); if (peek(getpid(), v, g_ptrs[g_nptrs].w, 16)) g_nptrs++;
    }
}
static struct poke { int rec; uint32_t at, to; uint8_t size; } g_poke[64]; static int g_npoke;   /* what calls leave in memory, once they return */
static int outs(uint32_t idx, uint32_t nth, uint32_t esp, int later) {
    int n = 0;
    for (int i = 0; i < g_nset; i++) if (g_set[i].kind == M_OUT && (g_set[i].at & 0x7fff) == idx && g_set[i].nth == nth) {
        uint32_t arg = g_set[i].at >> 15 & 15, to = GAME_VAR(uint32_t, arg == OUT_ECX ? esp - 8 : esp + 4 + 4 * arg) + (g_set[i].at >> 19 & 0xfff); n++;
        if (later) { if (g_npoke < 64) g_poke[g_npoke++] = (struct poke){ g_nrec, to, g_set[i].to, g_set[i].size }; }
        else { struct iovec l = { &g_set[i].to, g_set[i].size }, r = { (void *)(uintptr_t)to, l.iov_len }; process_vm_writev(getpid(), &l, 1, &r, 1, 0); }
    }
    return n;
}
/* what the tested function itself passed to each call that was made: only told about, as unused bits may differ */
#define TRAP_ADDR 0xb0fff0   /* see thunk.c */
static uint32_t g_args[1200]; static int g_nargs; static uint32_t g_direct, g_directend;   /* where such calls return to */
static void pass(uint32_t idx, uint32_t esp) {
    const struct fn *f = &g_fn[idx]; int n = f->nargs < 32 ? f->nargs : 32, ecx = f->conv == CONV_THIS || f->conv == CONV_FAST; if (GAME_VAR(uint32_t, esp) - g_direct >= g_directend - g_direct || g_nargs + n + 3 > 1200) return;
    g_args[g_nargs++] = idx; g_args[g_nargs++] = n + 1; uint32_t v = ecx ? GAME_VAR(uint32_t, esp - 8) : 0; g_args[g_nargs++] = on_stack(v) ? 1 : v;
    for (int j = 0; j < n; j++) { v = GAME_VAR(uint32_t, esp + 4 + 4 * j); g_args[g_nargs++] = on_stack(v) ? 1 : v; }
}
static struct { uint32_t was, to; } *g_pops;   /* shared: an empty function that takes the wrong number of arguments, and the right one */
static struct death { uint32_t sig, at, addr, esp, n, fn[4]; } *g_deaths, *g_death, *g_mine;   /* shared: where the original and the C version died, and the last calls of that one, in each test within a test */
static void death(int sig, siginfo_t *si, void *uc) {
    const greg_t *r = ((ucontext_t *)uc)->uc_mcontext.gregs; struct death *d = g_mine; d->at = r[REG_EIP]; d->addr = (uint32_t)(uintptr_t)si->si_addr; d->esp = r[REG_ESP]; d->sig = sig;
    for (;;) raise(SIGSTOP);
}
void check_call(uint32_t fn, int pops) {   /* the C version is about to call fn */
    if (g_child && g_mine) g_mine->fn[g_mine->n++ & 3] = fn;
    uint32_t i = (fn - g_dummy) / DUMMY_SIZE; if (!g_child || !g_dummy || fn < g_dummy || i >= DUMMIES || pops > 32 || (int)i == pops) return;
    g_pops->was = fn; g_pops->to = dummy(pops); _exit(77);
}
static int g_ndummy; static uint32_t g_lastdummy;
CDECLCALL uint32_t check_dummy(uint32_t i, uint32_t esp) {
    record(0xd0000000 | i, esp, i); g_ndummy++; g_lastdummy = dummy(i); if (g_called == -1) g_called = DUMMY_IDX, g_calln = g_ndummy;
    outs(DUMMY_IDX, g_ndummy, esp, 0);
    for (int k = 0; k < g_nset; k++) if (g_set[k].at == DUMMY_IDX && g_set[k].nth == g_ndummy) return g_set[k].to;
    return 0;
}
HOST_SIG(check_dummy, CONV_CDECL, uint32_t, (uint32_t i, uint32_t esp));
static struct solved *g_sol;
static uint32_t cold_site(struct fn *f, uint32_t esp), g_goto; static int visit(struct fn *f, uint32_t esp);
CDECLCALL uint32_t check_enter(uint32_t idx, uint32_t esp) {
    struct fn *f = &g_fn[idx];
    if (g_child) {
        if (g_directend && !g_scout) pass(idx, esp);
        uint32_t k = ++g_seen[idx]; if (g_called == -1) { g_called = idx; g_calln = k; if (g_scout) g_sol->in = idx, g_sol->nth = k; }
        for (int i = 0; i < g_nset; i++) if (g_set[i].at == idx && (g_set[i].nth == k || !g_set[i].nth)) {
            if (g_set[i].kind == M_SKIP) {
                int n = f->nargs < 32 ? f->nargs : 32; g_skipval = g_set[i].to;
                record(idx, esp, n); g_unfilled |= f->conv != CONV_CDECL && GAME_VAR(uint32_t, esp - 8) - esp < g_testesp - esp; outs(idx, k, esp, 0);
                return g_skipped + 8 * (f->conv == CONV_CDECL ? 0 : n);
            }
            if (g_nrec < 512) { outs(idx, k, esp, 1); g_rec[g_nrec++] = (struct rec){ f, GAME_VAR(uint32_t, esp), esp, 0, 0, 1, g_set[i].to }; GAME_VAR(uint32_t, esp) = g_leave; }
            return f->orig;
        }
        if (g_nset && g_nrec < 512 && outs(idx, k, esp, 1)) { g_rec[g_nrec++] = (struct rec){ f, GAME_VAR(uint32_t, esp), esp, 0, 0, 2 }; GAME_VAR(uint32_t, esp) = g_leave; return f->orig; }
    }
    if (f->import) return f->orig;
    if (g_child && g_nest && f->cold) return visit(f, esp) ? g_goto : f->orig;
    if (g_child || g_nrec == 512) return f->orig;
    if (g_cold) return cold_site(f, esp);
    uint32_t call = ++f->calls;
    if (call != f->next || f->checked >= g_max || f->bad >= 3) return f->orig;
    f->next = call < 6 || call / 3 < g_step ? call + 1 : call + call / 3;
    pid_t pid = split(10000);
    if (pid < 0) return f->orig;
    g_rec[g_nrec++] = (struct rec){ f, GAME_VAR(uint32_t, esp), esp, call, pid };
    GAME_VAR(uint32_t, esp) = g_leave;
    return pid ? f->orig : f->c;
}
HOST_SIG(check_enter, CONV_CDECL, uint32_t, (uint32_t idx, uint32_t esp));

/* what the original never wrote on its stack is full of these in tests, and then it doesn't matter what the C version has there */
#define UNSET 0xa5
extern uint32_t g_clean_fill;
static uint32_t differ(uint32_t orig, uint32_t c) {
    if (orig != c && on_stack(orig) && on_stack(c)) return 0;   /* where its own variables are */
    uint32_t d = orig ^ c; for (int i = 0; d && i < 32; i += 8) if ((orig >> i & 0xff) == UNSET) d &= ~(0xffu << i);
    return d;
}
static int calls_differ(const uint32_t *a, const uint32_t *b, int n) { for (int i = 0; i < n; i++) if (differ(a[i], b[i]) && (a[i] & 0xff) != UNSET) return i + 1; return 0; }
static uint8_t g_buf[4096], g_buf0[4096];
static int peek(pid_t pid, uint32_t at, void *to, size_t n) {
    struct iovec l = { to, n }, r = { (void *)(uintptr_t)at, n };
    return process_vm_readv(pid, &l, 1, &r, 1, 0) == (ssize_t)n;
}
static int g_shown, g_words; static char g_text[700];
static int pages(pid_t pid, uint32_t lo, uint32_t n, uint64_t *to) {
    char p[40]; snprintf(p, sizeof p, "/proc/%d/pagemap", (int)pid);
    int fd = open(p, O_RDONLY); if (fd < 0) return 0;
    ssize_t r = pread(fd, to, n * 8, (off_t)(lo >> 12) * 8); close(fd);
    return r == (ssize_t)n * 8;
}
/* child pid (the C version) against the original: this process, or child orig. Pages still shared between them are skipped */
static void compare(pid_t orig, pid_t pid, uint32_t lo, uint32_t hi) {
    static uint64_t pa[1 << 17], pb[1 << 17];
    uint32_t base = lo & ~4095u, n = (hi - base + 4095) >> 12;
    int known = n <= 1 << 17 && pages(orig ? orig : getpid(), base, n, pa) && pages(pid, base, n, pb);
    for (uint32_t k = 0; k < n; k++) {
        const uint64_t pfn = (1ull << 55) - 1;
        if (known && (pa[k] >> 63) && (pb[k] >> 63) && (pa[k] & pfn) && (pa[k] & pfn) == (pb[k] & pfn)) continue;
        if (known && !(pa[k] >> 62) && !(pb[k] >> 62)) continue;   /* neither ever touched it */
        uint32_t a = base + k * 4096, z = a + 4096; if (a < lo) a = lo & ~3u; if (z > hi) z = hi;
        if (a >= z) continue;
        const uint8_t *o = (const uint8_t *)(uintptr_t)a;
        if (orig) { if (!peek(orig, a, g_buf0, z - a)) { g_words++; snprintf(g_text, sizeof g_text, " cannot read the original at %08x: %s", a, strerror(errno)); return; } o = g_buf0; }
        if (!peek(pid, a, g_buf, z - a)) { g_words++; snprintf(g_text, sizeof g_text, " cannot read the child at %08x: %s", a, strerror(errno)); return; }
        if (!memcmp(o, g_buf, z - a)) continue;
        for (uint32_t i = 0; i + 4 <= z - a; i += 4) {
            uint32_t x, c; memcpy(&x, o + i, 4); memcpy(&c, g_buf + i, 4);
            if (!(orig ? differ(x, c) : x ^ c)) continue;
            g_words++;
            if (g_shown++ < 5) { uint32_t was = 0; if (orig) peek(getpid(), a + i, &was, 4); snprintf(g_text + strlen(g_text), sizeof g_text - strlen(g_text), orig ? " %08x original %08x c %08x before %08x," : " %08x original %08x c %08x,", a + i, x, c, was); }
        }
    }
}
static void compare_all(pid_t orig, pid_t pid, uint32_t stack) {
    g_shown = g_words = 0; g_text[0] = 0;
    uint8_t *lo, *hi; ymalloc_span(&lo, &hi);
    compare(orig, pid, (uint32_t)(uintptr_t)lo, (uint32_t)(uintptr_t)hi);
    const void *p; size_t n;
    for (int i = 0; det_trace_data(i, &p, &n); i++) compare(orig, pid, (uint32_t)(uintptr_t)p, (uint32_t)(uintptr_t)p + n);
    compare(orig, pid, stack, (uint32_t)(uintptr_t)cur_teb()->stack_base);
}
static int died(int st) { return WIFSIGNALED(st) && WTERMSIG(st) == SIGALRM ? 0 : 1; }

/* ---- YGO_COLD ---- */
static void block_trap(int sig, siginfo_t *si, void *uc_) {
    ucontext_t *uc = uc_; uint32_t a = uc->uc_mcontext.gregs[REG_EIP] - 1;
    for (int l = g_nlvl; l--;) for (int i = 0; i < g_lvl[l]->nb; i++) if (g_lvl[l]->b[i] == a) {
        if (l == g_nlvl - 1) g_hit[MAXB * l + i] = 1;
        *(uint8_t *)(uintptr_t)a = g_lvl[l]->b0[i]; uc->uc_mcontext.gregs[REG_EIP] = a; return;
    }
    death(sig, si, uc_);
}
static void find_objects(void) {
    static int at = 0; if (at++ % 400) return;
    for (int i = 0; i < g_nobj; i++) g_obj[i].n = 0;
    uint8_t *lo, *hi; ymalloc_span(&lo, &hi); const void *p = lo; size_t n = hi - lo;
    for (int k = 0;; k++) {
        const uint32_t *w = p;
        for (size_t i = 0; i < n / 4; i++) {
            if (w[i] < 0x5da000 || w[i] >= 0xa00000 || (w[i] & 3)) continue;
            int l = 0, h = g_nobj;
            while (l < h) { int m = (l + h) / 2; if (g_obj[m].v < w[i]) l = m + 1; else h = m; }
            if (l == g_nobj || g_obj[l].v != w[i]) continue;
            struct obj *o = &g_obj[l]; uint32_t s = o->n < 16 ? o->n : rnd() % (o->n + 1);
            if (s < 16) o->at[s] = (uint32_t)(uintptr_t)&w[i];
            o->n++;
        }
        if (!det_trace_data(k, &p, &n)) break;
    }
}
static int readable(uint32_t a) { uint8_t x[4]; return a > 0x10000 && peek(getpid(), a, x, 4); }
static uint32_t object_for(struct cold *c) {
    if (!c->nv) return 0;
    find_objects();
    int s = rnd() % c->nv;
    for (int i = 0; i < c->nv; i++) {
        int j = (i + s) % c->nv; uint32_t at = c->v[j].global ? c->v[j].base : 0;
        for (int k = 0; !at && k < g_nobj; k++) if (g_obj[k].v == c->v[j].base && g_obj[k].n) at = g_obj[k].at[rnd() % (g_obj[k].n < 16 ? g_obj[k].n : 16)];
        for (int k = 0; at && k < c->v[j].n; k++) {
            if (k) { if (!readable(at)) { at = 0; break; } at = GAME_VAR(uint32_t, at); if (!at) break; }
            at += c->v[j].off[k];
        }
        if (at && readable(at)) return at;
    }
    return 0;
}
static const uint16_t g_top[] = { 2, 4, 16, 80, 256, 4096 };
static uint32_t pick(struct cold *c) {
    uint32_t r = rnd() % 5;
    if (r < 3 && c->nk) { uint32_t k = c->k[rnd() % c->nk]; return r ? k + (rnd() & 1 ? rnd() % 3 - 1 : 0) : k && k < 0x10000 ? rnd() % (k + 2) : k; }
    return r == 3 ? rnd() & 1 : rnd() % g_top[rnd() % 6];
}
/* small numbers in what the function will look at */
static void vary(struct cold *c, struct input *I) {
    const uint32_t *arg = I->arg; int n = I->n;
    for (int tries = 1 + rnd() % 6; tries--;) {
        uint32_t at, size, now = 0;
        if (c->ng && (!c->nf || (rnd() & 1))) { int i = rnd() % c->ng; at = c->g[i].at; size = c->g[i].size; }
        else if (c->nf) {
            int i = rnd() % (n + 1), j = rnd() % c->nf; at = i == n ? I->ecx : arg[i]; if (at < 0x10000) continue;
            if (!(rnd() % 3)) { uint32_t q; if (peek(getpid(), at + c->fld[j].at, &q, 4) && q > 0x10000) at = q, j = rnd() % c->nf; }
            at += c->fld[j].at; size = c->fld[j].size;
        } else break;
        if (at < 0x5f0000 || (at >= 0x00b00000 && at < 0x00d00000) || !peek(getpid(), at, &now, size)) continue;
        if (now >= 0x10000 && now < 0xffff0000 && rnd() % 8) continue;
        I->m[I->nm++] = (struct mut){ M_MEM, size, 0, at, pick(c), 0 };
    }
}
/* the original and the C version of c with these arguments, in two children (returns 1 there, with g_goto set) */
static void prepare(uint32_t esp, const struct input *I) {
    g_clean_fill = UNSET * 0x01010101u; memset(g_seen, 0, sizeof g_seen); g_nset = g_ncalls = g_ndummy = g_nptrs = g_npoke = g_unfilled = g_nargs = g_directend = 0; g_testesp = esp; g_called = 0;
    for (int i = 0; i < I->nm; i++) {
        const struct mut *m = &I->m[i]; if (m->kind != M_MEM) { g_set[g_nset++] = *m; continue; }
        float f; double d; memcpy(&f, &m->to, 4); d = f;
        struct iovec l = { m->size == 8 ? (void *)&d : (void *)&m->to, m->size }, r = { (void *)(uintptr_t)m->at, m->size }; process_vm_writev(getpid(), &l, 1, &r, 1, 0);
    }
    for (int i = 0; i < I->n; i++) GAME_VAR(uint32_t, esp + 4 + 4 * i) = I->arg[i];
    GAME_VAR(uint32_t, esp - 8) = I->ecx; GAME_VAR(uint32_t, esp - 12) = I->edx;
}
static int noskip(uint32_t a) {   /* YGO_NOSKIP=ADDR,..: calls that fill in something the caller goes on to use */
    static uint32_t l[32]; static int n = -1;
    if (n < 0) { n = 0; const char *e = getenv("YGO_NOSKIP"); while (e && *e && n < 32) { l[n++] = strtoul(e, NULL, 16); if ((e = strchr(e, ','))) e++; } }
    for (int i = 0; i < n; i++) if (l[i] == a) return 1;
    return 0;
}
/* both versions died: if it was at the same place with the same memory, the blocks before that one did the same too */
static void both_died(struct cold *c, uint32_t esp, const struct input *I, const pid_t *pid, const uint8_t *hit) {
    const struct death *o = &g_death[0], *n = &g_death[1]; int new = 0;
    for (int i = 0; i < c->nb; i++) new += hit[i] && !c->hit[i] && !c->chit[i];
    if (!new || o->sig != n->sig || o->addr != n->addr) return;
    uint32_t end = c->end, pc = 0;
    if (o->at >= c->addr && o->at < end) { if (n->at >= 0x401000 && n->at < 0x5da000) return; pc = o->at; }
    else {
        if (o->at != n->at) return;
        static uint32_t w[1 << 14]; uint32_t lo = esp - o->esp > sizeof w ? esp - sizeof w : o->esp & ~3u; if (!peek(pid[0], lo, w, esp - lo)) return;
        for (int i = (esp - lo) / 4; i-- && !pc;) if (w[i] > c->addr + 5 && w[i] < end) { const uint8_t *p = (const uint8_t *)(uintptr_t)w[i]; if (p[-5] == 0xe8 || (p[-2] == 0xff && (p[-1] & 0x38) == 0x10) || (p[-3] == 0xff && (p[-2] & 0x38) == 0x10) || (p[-6] == 0xff && (p[-5] & 0x38) == 0x10)) pc = w[i] - 1; }
        if (!pc) return;
    }
    static uint32_t ca[600], cb[600]; int na = 0, nb = 0; peek(pid[0], (uint32_t)(uintptr_t)&g_ncalls, &na, 4); peek(pid[1], (uint32_t)(uintptr_t)&g_ncalls, &nb, 4);
    if (na != nb || (na && !(peek(pid[0], (uint32_t)(uintptr_t)g_calls, ca, na * 4) && peek(pid[1], (uint32_t)(uintptr_t)g_calls, cb, na * 4) && !calls_differ(ca, cb, na)))) return;
    compare_all(pid[0], pid[1], esp + 4 + 4 * c->f->nargs); if (g_words) return;
    int x = c->nb; while (x-- && c->b[x] > pc) {}
    if (x >= 0 && pc == o->at && pc - c->b[x] < 10 && o->addr < 0x1000) { const uint8_t *p = (const uint8_t *)(uintptr_t)c->b[x]; if ((*p == 0x31 || *p == 0x33) && p[1] >= 0xc0 && (p[1] >> 3 & 7) == (p[1] & 7)) x = -1; }   /* that's all it can do */
    keep(c, esp, I);
    for (int i = 0; i < c->nb; i++) if (hit[i] && i != x) c->chit[i] = 1;
}
static int cold_run(struct fn *site, struct cold *c, uint32_t esp, const struct input *I, int nest) {
    for (int i = 0; i < I->nm; i++) if (I->m[i].kind == M_SKIP && I->m[i].at != DUMMY_IDX && noskip(g_fn[I->m[i].at].h->addr)) return 0;
    if (!c->end) {
        uint32_t last = c->addr; for (int i = 0; i < c->nb; i++) if (c->b[i] > last) last = c->b[i];
        c->end = last + 4096; for (int i = 0; i < g_nfn; i++) if (g_fn[i].h->addr > last && g_fn[i].h->addr < c->end) c->end = g_fn[i].h->addr;
    }
    const uint32_t *arg = I->arg, ecx = I->ecx, edx = I->edx; int n = I->n;
    struct fn *f = c->f; uint8_t *hit = g_hit + MAXB * g_nlvl; memset(hit, 0, MAXB); g_tests++;
    pid_t pid[2]; g_pops->was = 0; g_death = g_deaths + 2 * g_nlvl; memset(g_death, 0, 2 * sizeof *g_death);
    for (int k = 0; k < 2; k++) {
        pid[k] = split(k ? 2500 : 500);
        if (pid[k] < 0) { if (k) { kill(pid[0], SIGKILL); waitpid(pid[0], NULL, 0); } return 0; }
        if (pid[k]) continue;
        prepare(esp, I);
        g_direct = k ? TRAP_ADDR : c->addr; g_directend = k ? TRAP_ADDR + 1 : c->end; g_mine = &g_death[k]; struct sigaction sa = {0}; sa.sa_sigaction = death; sa.sa_flags = SA_SIGINFO | SA_ONSTACK; static const int bad[] = { SIGSEGV, SIGTRAP, SIGBUS, SIGFPE, SIGILL }; for (int i = 0; i < 5; i++) sigaction(bad[i], &sa, NULL);
        if (!k && c->nb) {
            g_lvl[g_nlvl++] = c;
            struct sigaction sa = {0}; sa.sa_sigaction = block_trap; sa.sa_flags = SA_SIGINFO | SA_ONSTACK | SA_NODEFER; sigaction(SIGTRAP, &sa, NULL);
            for (int i = 0; i < c->nb; i++) GAME_VAR(uint8_t, c->b[i]) = 0xcc;
        }
        if (!k && nest && g_nlvl < 3) { g_nest = g_weak = 1; g_tests = 0; g_way = NULL; }
        g_rec[g_nrec++] = (struct rec){ f, GAME_VAR(uint32_t, esp), esp, c->tries, 0 };
        GAME_VAR(uint32_t, esp) = g_leave;
        g_goto = k ? f->c : f->orig;
        return 1;
    }
    int st[2] = {0};
    for (int k = 0; k < 2; k++) while (waitpid(pid[k], &st[k], WUNTRACED) < 0 && errno == EINTR) {}
    char why[900] = ""; int isbad = 0, unfilled = 0;   /* 1 really different, 2 only what it returned or called, 3 maybe, in a variable */
    g_testesp = esp; int dead0 = WIFSTOPPED(st[0]) && g_death[0].sig, dead1 = WIFSTOPPED(st[1]) && g_death[1].sig;
    if (!WIFSTOPPED(st[0]) || dead0 || (WIFEXITED(st[1]) && WEXITSTATUS(st[1]) == 77)) { c->crash++; c->hang += !died(st[0]); if (dead0 && dead1) both_died(c, esp, I, pid, hit); }   /* these arguments are no good */
    else {
        int left = c->left; for (int i = 0; i < c->nb; i++) if (hit[i] && !c->hit[i]) { c->hit[i] = 1; c->left--; }
        if (c->left < left || !c->nold) keep(c, esp, I);
        if (!WIFSTOPPED(st[1]) || dead1) { const struct death *d = &g_death[1]; isbad = 1; snprintf(why, sizeof why, "%s %d", died(st[1]) ? "CRASH" : "HANG", dead1 ? (int)d->sig : WIFSIGNALED(st[1]) ? WTERMSIG(st[1]) : WEXITSTATUS(st[1]));
            int m = strlen(why); if (d->at) m += snprintf(why + m, sizeof why - m, " at %x on %x", d->at, d->addr);
            for (uint32_t i = d->n > 4 ? d->n - 4 : 0; i < d->n; i++) m += snprintf(why + m, sizeof why - m, "%s%x", i + 4 == d->n || !i ? " after calls " : " ", d->fn[i & 3]); }
        else {
            uint32_t a[3], b[3];
            if (!peek(pid[0], (uint32_t)(uintptr_t)&g_result, a, sizeof a) || !peek(pid[1], (uint32_t)(uintptr_t)&g_result, b, sizeof b)) yfatal("check: cannot read the child");
            compare_all(pid[0], pid[1], esp + 4 + 4 * f->nargs);
            static uint32_t ca[600], cb[600]; int na = 0, nb = 0; peek(pid[0], (uint32_t)(uintptr_t)&g_ncalls, &na, 4); peek(pid[1], (uint32_t)(uintptr_t)&g_ncalls, &nb, 4);
            int calls = na == nb && (!na || (peek(pid[0], (uint32_t)(uintptr_t)g_calls, ca, na * 4) && peek(pid[1], (uint32_t)(uintptr_t)g_calls, cb, na * 4) && !calls_differ(ca, cb, na)));
            if (a[2] != b[2]) { isbad = 1; snprintf(why, sizeof why, "STACK popped %d instead of %d", (int)(b[2] - esp - 4), (int)(a[2] - esp - 4)); }
            else if (g_words) { isbad = 1; snprintf(why, sizeof why, "MEM %d words:%s", g_words, g_text); }
            else if (f->isvoid != 1 && (differ(a[0], b[0]) & f->mask || (f->isvoid == RET64 && differ(a[1], b[1])))) { isbad = 2; snprintf(why, sizeof why, "EAX original %08x c %08x", a[0], b[0]); }
            else if (!calls) { int k = 0; while (k < na && k < nb && (!differ(ca[k], cb[k]) || (ca[k] & 0xff) == UNSET)) k++; isbad = 2; snprintf(why, sizeof why, "CALLS word %d of %d original %x c %x", k, na, ca[k], cb[k]); }
            else {
                static typeof(g_ptrs[0]) pa[64], pb[64]; int n = 0, m = 0; peek(pid[0], (uint32_t)(uintptr_t)&g_nptrs, &n, 4); peek(pid[1], (uint32_t)(uintptr_t)&g_nptrs, &m, 4); c->ok += !g_vary;
                if (n && n == m && c->ptr < 2 && !g_vary && peek(pid[0], (uint32_t)(uintptr_t)g_ptrs, pa, sizeof pa) && peek(pid[1], (uint32_t)(uintptr_t)g_ptrs, pb, sizeof pb))
                    for (int i = 0; i < n && !*why; i++) for (int w = 0; w < 4 && !*why; w++) if (pa[i].w[w] && differ(pa[i].w[w], pb[i].w[w]) && !on_stack(pa[i].w[w])) { isbad = 3; snprintf(why, sizeof why, "PTR call of %x, argument %d points to a local, word %d there: original %x c %x", ca[pa[i].call] < 0x8000 ? g_fn[ca[pa[i].call]].h->addr : ca[pa[i].call], pa[i].arg, w, pa[i].w[w], pb[i].w[w]); }
            }
        }
        if (isbad) peek(pid[0], (uint32_t)(uintptr_t)&g_unfilled, &unfilled, 4);
        if (!isbad && !g_vary && c->nargs < 40) {
            static uint32_t pa[1200], pb[1200]; int n = 0, m = 0, i = 0, j; peek(pid[0], (uint32_t)(uintptr_t)&g_nargs, &n, 4); peek(pid[1], (uint32_t)(uintptr_t)&g_nargs, &m, 4); peek(pid[0], (uint32_t)(uintptr_t)&g_unfilled, &unfilled, 4);
            if (!unfilled && n && m && peek(pid[0], (uint32_t)(uintptr_t)g_args, pa, n * 4) && peek(pid[1], (uint32_t)(uintptr_t)g_args, pb, m * 4)) for (; i < n; i += 2 + pa[i + 1]) {
                if (i >= m || pa[i] != pb[i]) { snprintf(why, sizeof why, "ARGS calls %x, c %x", g_fn[pa[i]].h->addr, i < m ? g_fn[pb[i]].h->addr : 0); break; }
                for (j = 0; j < (int)pa[i + 1]; j++) if (differ(pa[i + 2 + j], pb[i + 2 + j]) && (pa[i + 2 + j] & 0xff) != UNSET) break;
                if (j < (int)pa[i + 1]) { snprintf(why, sizeof why, "ARGS call of %x, %s %d original %x c %x", g_fn[pa[i]].h->addr, j ? "argument" : "ecx", j - 1, pa[i + 2 + j], pb[i + 2 + j]); break; }
            }
            if (*why && ++c->nargs <= 3) { char l[1200]; int k = snprintf(l, sizeof l, "%08x try %d %s\n", c->addr, c->tries, why); if (write(g_log, l, k) < 0) {} }
            *why = 0;
        }
        int nth = 1; if (isbad && unfilled) c->crash++;
        else if (g_vary) nth = isbad ? ++c->vbad : (c->vok++, 0);
        else if (isbad) nth = isbad == 1 ? ++c->bad : isbad == 2 ? ++c->eax : ++c->ptr;
        if (isbad && !unfilled && nth <= (isbad == 1 ? 4 : 2)) {
            char l[2000]; int m = snprintf(l, sizeof l, "%s %08x try %d %s | from %08x ecx %08x edx %08x args", g_vary ? "VARIED" : "COLD", c->addr, c->tries, why, site->h->addr, ecx, edx);
            for (int i = 0; i < n; i++) m += snprintf(l + m, sizeof l - m, " %x", arg[i]);
            for (int i = 0; i < I->nm && m < 1900; i++) { const struct mut *q = &I->m[i]; m += q->kind == M_OUT ? snprintf(l + m, sizeof l - m, "%s %x#%d.%d+%x=%x", i ? "" : " with", (q->at & 0x7fff) == DUMMY_IDX ? 0 : g_fn[q->at & 0x7fff].h->addr, q->nth, q->at >> 15 & 15, q->at >> 19 & 0xfff, q->to) : q->at == DUMMY_IDX ? snprintf(l + m, sizeof l - m, "%s empty#%d=%x", i ? "" : " with", q->nth, q->to) : q->kind == M_MEM ? snprintf(l + m, sizeof l - m, "%s %x=%x", i ? "" : " with", q->at, q->to) : snprintf(l + m, sizeof l - m, "%s %s%s%x#%d=%x", i ? "" : " with", q->kind == M_SKIP ? "!" : "", g_fn[q->at].import && g_fn[q->at].h->name ? g_fn[q->at].h->name : "", g_fn[q->at].h->addr, q->nth, q->to); }
            l[m++] = '\n'; if (write(g_log, l, m) < 0) {}
        }
    }
    for (int k = 0; k < 2; k++) { kill(pid[k], SIGKILL); waitpid(pid[k], NULL, 0); }
    return 0;
}
static uint32_t g_fake; static int g_explore, g_why;
static int limit(struct cold *c, uint32_t *arg, int n, int changed) {
    for (int i = 0; i < c->nr; i++) if (c->r[i].i < 32 && arg[c->r[i].i] - c->r[i].lo >= c->r[i].hi - c->r[i].lo) { if (!changed) return 0; arg[c->r[i].i] = c->r[i].lo + rnd() % (c->r[i].hi - c->r[i].lo); }
    for (int i = 0; i < n; i++) if (arg[i] >= 0x00b00000 && arg[i] < 0x00d00000) arg[i] = 0;   /* leftovers that point into our own stubs */
    return 1;
}
/* arguments for a forced call of c, from a call of site */
static void make_args(struct fn *site, struct cold *c, uint32_t esp, struct input *I, int change) {
    struct fn *f = c->f; uint32_t *arg = I->arg, *ecx = &I->ecx; I->nm = I->seq = 0; I->edx = GAME_VAR(uint32_t, esp - 12); uint32_t ob = 0; int n = f->nargs < 32 ? f->nargs : 32;
    *ecx = GAME_VAR(uint32_t, esp - 8);
    for (int i = 0; i < n; i++) arg[i] = GAME_VAR(uint32_t, esp + 4 + 4 * i);
    if (f->conv == CONV_THIS && (c->key != site->conv * 64 + site->nargs || (rnd() & 1)) && (ob = object_for(c))) *ecx = ob;
    for (int i = site->nargs; i < n; i++) if (rnd() % 4) arg[i] = rnd() % 3 ? pick(c) : esp + 4096 + rnd() % 256 * 4;
    if (change) for (int i = 0; i < n; i++) if (arg[i] < 0x10000 && (rnd() & 1)) arg[i] = pick(c);
    limit(c, arg, n, 1); I->n = n;
}
static int g_varied;   /* YGO_VARY=N: up to N runs of each with other values where the original reads */
static int flips(const struct cold *c) { if (!c->scouted) return 1; for (int i = 0; i < c->nfl; i++) if (c->fl[i].seen < 3 && !c->fl[i].dead && c->fl[i].tried < (c->fl[i].call ? 2 : 6)) return 1; return 0; }
static int varies(const struct cold *c) { if (!g_varied || c->vruns >= g_varied) return 0; if (!c->scouted) return 1; for (int i = 0; i < c->nrd; i++) if (c->rd[i].ok < 3 && c->rd[i].tried < 12) return 1; return 0; }
static int usable(const struct cold *c) { return c->f && !c->only && c->bad < 4 && (c->hang < 5 || c->ok) && (c->left || c->ok < 16 || (g_explore && (flips(c) || varies(c)))) && c->eax < 60 + 4 * c->ok; }
static int cold_open(const struct cold *c) { return usable(c) && c->now < (g_max + WAVES - 1) / WAVES * (c->crash * 2 > c->tries ? 4 : 2) + (c->left ? c->nnew < 8 ? c->nnew : 8 : 0); }
static int nest_open(const struct cold *c) { return usable(c) && c->ntries < 2 * g_max; }

#define FAKES 40
#define FAKE_SIZE 0x4000
static int is_code(uint32_t a) { return (a >= 0x401000 && a < 0x5da000) || (a >= THUNK_BASE && a < THUNK_BASE + THUNK_MAX * THUNK_SIZE) || (a >= (uint32_t)(uintptr_t)g_code0 && a < (uint32_t)(uintptr_t)g_code); }
static uint32_t addr_of(int i) { return i == DUMMY_IDX ? g_lastdummy : g_fn[i].h->addr; }
/* runs the original with I, watched: g_sol is what to change to get further (1 in the child) */
static int scout(struct cold *c, uint32_t esp, const struct input *I) {
    static uint8_t seen[MAXB]; memcpy(seen, c->hit, c->nb); g_sol->n = g_sol->ended = 0; g_sol->fix.kind = 0;
    struct solve_job j = { g_sol, c->b, seen, c->nb, c->addr, c->f->orig, esp, I->ecx, I->edx, rnd(), g_fake + I->seq % FAKES * FAKE_SIZE + 0x1000, dummy, is_code, addr_of };
    pid_t pid = split(400); if (pid < 0) return 0;
    if (!pid) {
        for (int l = g_nlvl; l--;) for (int i = 0; i < g_lvl[l]->nb; i++) GAME_VAR(uint8_t, g_lvl[l]->b[i]) = g_lvl[l]->b0[i];
        prepare(esp, I); g_scout = 1;
        g_rec[g_nrec++] = (struct rec){ NULL, GAME_VAR(uint32_t, esp), esp }; GAME_VAR(uint32_t, esp) = g_leave;
        g_goto = solve_begin(&j); return 1;
    }
    while (waitpid(pid, NULL, 0) < 0 && errno == EINTR) {}
    if (!g_sol->ended && g_sol->in >= 0 && addr_of(g_sol->in) == g_sol->to) g_sol->fix = (struct mut){ M_SKIP, 4, g_sol->nth, g_sol->in, rnd() & 1, 0 };
    return 0;
}
static int add(struct input *I, uint32_t esp, const struct mut *m) {
    if (m->kind == M_POPS) {
        for (int k = I->nm; k--;) {
            uint32_t i = (I->m[k].to - g_dummy) / DUMMY_SIZE + m->to; if (I->m[k].to - g_dummy >= DUMMIES * DUMMY_SIZE) continue;
            if (i > 32) return 0; I->m[k].to = dummy(i); return 1;
        }
        return 0;
    }
    if (m->kind == M_REG) { uint32_t *r = m->at == 1 ? &I->ecx : &I->edx; if (*r != m->was) return 0; *r = m->to; I->seq++; return 1; }
    if (m->kind == M_MEM) {
        uint32_t i = m->at - (esp + 4); int sh = 8 * (i & 3); uint32_t bits = m->size > 3 ? ~0u : (1u << 8 * m->size) - 1;
        if (i < 4u * I->n) {
            if (m->size > 4 || (((I->arg[i / 4] >> sh) ^ m->was) & bits)) return 0;
            I->arg[i / 4] = (I->arg[i / 4] & ~(bits << sh)) | (m->to & bits) << sh; I->seq++; return 1;
        }
        if (m->at < 0x5f0000 || (m->at >= 0x00b00000 && m->at < 0x00d00000) || (m->at >= 0x60000000 && m->at < 0x70000000) || is_code(m->at)) return 0;
        uint8_t now[8]; uint32_t v; if (!peek(getpid(), m->at, now, m->size)) return 0;
        for (int k = 0; k < I->nm; k++) if (I->m[k].kind == M_MEM && I->m[k].size <= 4) for (int b = 0; b < I->m[k].size; b++) if (I->m[k].at + b - m->at < m->size) now[I->m[k].at + b - m->at] = I->m[k].to >> 8 * b;
        memcpy(&v, now, 4); if (m->size <= 4 && ((v ^ m->was) & bits)) return 0;   /* it wrote that itself */
    }
    I->seq++;
    for (int k = 0; k < I->nm; k++) if ((I->m[k].kind == M_MEM) == (m->kind == M_MEM) && I->m[k].at == m->at && I->m[k].nth == m->nth && I->m[k].size == m->size) { I->m[k].to = m->to; if (m->kind == M_SKIP) I->m[k].kind = M_SKIP; return 1; }
    if (m->kind == M_SKIP) for (int k = 0; k < I->nm; k++) if (I->m[k].kind == M_SKIP && I->m[k].at == m->at && I->m[k].nth + 1 == m->nth) { I->m[k].nth = 0; return 1; }   /* every time */
    if (I->nm == 40) return 0;
    I->m[I->nm++] = *m; return 1;
}
/* c with I, and what stops the original from coming back put right: 1 if it reached something new, -1 in a child */
static int attempt(struct fn *site, struct cold *c, uint32_t esp, struct input *I, int *runs) {
    for (int fix = 0; fix < 12; fix++) {
        int left = c->left, crash = c->crash; c->tries++; ++*runs;
        if (cold_run(site, c, esp, I, 0)) return -1;
        if (c->crash == crash) return c->left < left;
        if (g_pops->was && fix < 8) { int n = 0; for (int k = 0; k < I->nm; k++) if (I->m[k].kind == M_MEM && I->m[k].to == g_pops->was) I->m[k].to = g_pops->to, n++; if (n) continue; }
        if (scout(c, esp, I)) return -1;
        struct mut m = g_sol->fix; int no = m.kind && !add(I, esp, &m);
        if (g_why) { char l[200]; int n = snprintf(l, sizeof l, "%s %08x at %08x ended %d fix %d%s kind %d at %x to %x, %d steps\n", m.kind && !no ? "FIX" : "STUCK", c->addr, g_sol->at, g_sol->ended, fix, no ? " can't change" : "", m.kind, m.at, m.to, g_sol->steps); if (write(g_log, l, n) < 0) {} }
        if (!m.kind || no) return 0;
    }
    return 0;
}
/* conditions that aren't branches, and what calls return: the other way too */
static int flip(struct fn *site, struct cold *c, uint32_t esp, const struct input *from, const struct solved *s) {
    static struct input I; int runs = 0;
    for (int i = 0; i < s->nf && usable(c) && runs < g_explore; i++) {
        int k = 0; while (k < c->nfl && c->fl[k].at != s->f[i].at) k++;
        if (k == MAXF) break;
        struct flip *f = &c->fl[k]; if (k == c->nfl) c->nfl++, f->at = s->f[i].at, f->call = s->f[i].call;
        f->seen |= s->f[i].seen; f->dead |= s->f[i].dead; if (f->seen == 3 || !s->f[i].m.kind || f->tried >= (f->call ? 2 : 6)) continue;
        f->tried++; I = *from; if (!add(&I, esp, &s->f[i].m)) continue;
        int was = c->ok + c->bad + c->eax;
        if (f->call) { c->tries++; runs++; if (cold_run(site, c, esp, &I, 0)) return 1; }
        else if (attempt(site, c, esp, &I, &runs) < 0) return 1;
        if (c->ok + c->bad + c->eax > was) f->seen = 3;
    }
    return 0;
}
/* other values in the memory it reads, so that a C version that reads the wrong place gets caught */
static uint32_t nudge(uint32_t v, int size) {
    switch (rnd() % 5) {
    case 0: return v ^ 1u << rnd() % (8 * size);
    case 1: return v ^ 1u << rnd() % 4;
    case 2: return v + 1;
    case 3: return v ? v - 1 : 1;
    default: return rnd() % 24;
    }
}
static int nudged(struct fn *site, struct cold *c, uint32_t esp, const struct input *from, const struct solved *s, struct input *q, int *nq) {
    static struct input I; static uint8_t in[MAXR], used[MAXR];
    for (int i = 0; i < s->nr; i++) { int k = 0; while (k < c->nrd && c->rd[k].by != s->r[i].by) k++; if (k == c->nrd && k < MAXR) c->rd[c->nrd++].by = s->r[i].by; in[i] = k; }
    if (s->nr) for (int round = 0, few = 0; round < 6 && varies(c) && usable(c); round++) {
        I = *from; memset(used, 0, sizeof used); int n = 0, one = -1;
        if (round & 1) { int s0 = rnd() % s->nr; for (int j = 0; j < s->nr; j++) { int i = (s0 + j) % s->nr; if (in[i] < MAXR && !(s->r[i].size == 4 && readable(s->r[i].v)) && (one < 0 || c->rd[in[i]].ok < c->rd[in[one]].ok)) one = i; } }
        for (int i = 0; i < s->nr; i++) {
            uint32_t v = s->r[i].v; int size = s->r[i].size, k = in[i]; if (k == MAXR || (size == 4 && readable(v))) { if (k < MAXR) c->rd[k].tried += round == 0; continue; }
            if (one >= 0 ? i != one : rnd() % (c->rd[k].ok < 3 ? few ? 4 : 2 : 6)) continue;
            uint32_t bits = size > 3 ? ~0u : (1u << 8 * size) - 1; struct mut m = { M_MEM, size, 0, s->r[i].at, nudge(v, size) & bits, v };
            if (add(&I, esp, &m)) used[k] = 1, n++;
        }
        if (!n) continue;
        limit(c, I.arg, I.n, 1);
        int ok = c->vok, crash = c->crash, hang = c->hang; c->tries++; c->vruns++; g_vary = 1; int child = cold_run(site, c, esp, &I, 0); g_vary = 0; if (child) return 1;
        if (c->vok > ok && *nq < 40) q[(*nq)++] = I;
        few = c->crash > crash; c->hang = hang; if (few) c->crash = crash, c->tries--;
        for (int k = 0; k < c->nrd; k++) if (used[k]) { if (c->rd[k].tried < 255) c->rd[k].tried++; if (c->vok > ok && c->rd[k].ok < 255) c->rd[k].ok++; }
    }
    return 0;
}
/* every other time with empty objects */
static int explore(struct fn *site, struct cold *c, uint32_t esp, const struct input *seed) {
    static struct input q[64], I; static struct solved s; static uint8_t tried[MAXB]; memset(tried, 0, c->nb);
    int nq = 1, runs = 0, empty = !(++c->nexp & 1);
    do {
        q[0] = *seed;
        if (empty) {
            q[0].nm = 0; if (c->f->conv != CONV_CDECL) q[0].ecx = g_fake + 0x1000;
            for (int i = 0; i < q[0].n; i++) if (rnd() & 1) q[0].arg[i] = rnd() % 3 ? pick(c) : g_fake + ++q[0].seq * FAKE_SIZE + 0x1000;
            limit(c, q[0].arg, q[0].n, 1);
        }
        if ((!c->ok || empty) && attempt(site, c, esp, &q[0], &runs) < 0) return 1;
        if (!c->ok) return 0;
    } while (empty && !c->left && c->ok < 8 && runs < g_explore && usable(c));
    if (c->left) for (int i = 0, k = rnd(); i < c->nold; i++) recall(&q[nq++], &c->old[(i + (unsigned)k) % c->nold], esp);
    for (int at = 0; at < nq && runs < g_explore && (c->left || flips(c) || varies(c)) && usable(c); at++) {
        if (scout(c, esp, &q[at])) return 1;
        s = *g_sol; c->scouted = 1; if (nudged(site, c, esp, &q[at], &s, q, &nq)) return 1; if (flip(site, c, esp, &q[at], &s)) return 1; for (int i = 0; i < c->nb; i++) c->state[i] |= s.state[i];
        for (int i = 0; i < s.n && runs < g_explore && usable(c); i++) {
            int b = s.l[i].block; if (c->hit[b] || tried[b] >= 6) continue;
            if (g_why) { char l[200]; int n = snprintf(l, sizeof l, "LEAD %08x to %08x kind %d at %x size %d nth %d was %x now %x, input %d with %d\n", c->addr, c->b[b], s.l[i].m.kind, s.l[i].m.at, s.l[i].m.size, s.l[i].m.nth, s.l[i].m.was, s.l[i].m.to, at, q[at].nm); if (write(g_log, l, n) < 0) {} }
            I = q[at]; if (!add(&I, esp, &s.l[i].m)) { c->why[b] |= 1; continue; }
            tried[b]++; int crash = c->crash, r = attempt(site, c, esp, &I, &runs); if (r < 0) return 1;
            c->why[b] |= c->crash > crash ? 2 : 4;
            if (r && nq < 64) q[nq++] = I;
        }
    }
    return 0;
}
static int explorable(const struct cold *c) { return g_explore && usable(c) && c->nexp < 3 * g_wave + c->nnew && (c->left || c->ok < 8 || flips(c)); }
static int cold_test(struct fn *site, struct cold *c, uint32_t esp) {
    static struct input I; int change = c->tries++ % 3, crash = c->crash; make_args(site, c, esp, &I, change); c->now++;
    if (change == 2) vary(c, &I);
    if (cold_run(site, c, esp, &I, 1)) return 1;
    return (c->crash == crash || !c->ok) && explorable(c) ? explore(site, c, esp, &I) : 0;
}
/* a call the game made itself, or a child on its way somewhere: tests the function with these arguments */
static int natural(struct fn *f, uint32_t esp) {
    struct cold *c = f->cold; static struct input I; uint32_t *arg = I.arg; int n = I.n = f->nargs < 32 ? f->nargs : 32;
    for (int round = 0; round < 3 && nest_open(c); round++) {
        if (g_weak && (c->nok || round || c->nweak++ >= 8)) return 0;
        if (round && !c->left) return 0;
        for (int i = 0; i < n; i++) arg[i] = GAME_VAR(uint32_t, esp + 4 + 4 * i);
        I.ecx = GAME_VAR(uint32_t, esp - 8); I.edx = GAME_VAR(uint32_t, esp - 12); I.nm = I.seq = 0;
        if (round) for (int i = 0; i < n; i++) if (arg[i] < 0x10000 && !(rnd() % 3)) arg[i] = pick(c);
        if (!limit(c, arg, n, round)) continue;
        int was = c->ok, crash = c->crash; if (round) vary(c, &I);
        c->tries++; c->ntries += !g_weak;
        if (cold_run(f, c, esp, &I, 1)) return 1;
        c->nok += c->ok - was;
        if (!round && !g_weak && c->crash == crash && explorable(c) && explore(f, c, esp, &I)) return 1;
    }
    return 0;
}
static void force(uint32_t at, uint32_t to) {   /* to: 1 take the branch, 0 don't, else go there */
    uint8_t *p = (uint8_t *)(uintptr_t)at; if (g_nundo == 512) return;
    g_undo[g_nundo].at = at; memcpy(g_undo[g_nundo++].b, p, 7);
    int n = *p == 0x0f ? 6 : 2;
    if (to > 1) { uint32_t rel = to - (at + 5); *p = 0xe9; memcpy(p + 1, &rel, 4); }
    else if (!to) memset(p, 0x90, n);
    else if (n == 2) *p = 0xeb;
    else p[0] = 0x90, p[1] = 0xe9;
}
static int path_open(const struct path *p) { return p->tries < 9 && p->hit < 4 && (p->hit || p->tries < 5) && p->to->f && nest_open(p->to); }
/* a child that calls c's function from site (its own call if not forced) and gets steered to an untested one */
static int drive(struct fn *site, struct cold *c, uint32_t esp, int forced) {
    struct path *best = NULL;
    for (int i = 0; i < c->np; i++) if (path_open(&c->p[i]) && (!best || c->p[i].tries < best->tries)) best = &c->p[i];
    if (!best) return 0;
    best->tries++; c->now++;
    static struct input I; I.n = 0; if (forced) make_args(site, c, esp, &I, rnd() & 1);
    pid_t pid = split(700); if (pid < 0) return 0;
    if (!pid) {
        for (int i = 0; i < I.n; i++) GAME_VAR(uint32_t, esp + 4 + 4 * i) = I.arg[i];
        if (forced) GAME_VAR(uint32_t, esp - 8) = I.ecx;
        for (int i = 0; i < best->n; i++) force(best->at[2 * i], best->at[2 * i + 1]);
        g_nest = 1; g_weak = 0; g_tests = 0; g_way = best;
        g_rec[g_nrec++] = (struct rec){ NULL, GAME_VAR(uint32_t, esp), esp, 0, 0 };
        GAME_VAR(uint32_t, esp) = g_leave; g_goto = c->f->orig;
        return 1;
    }
    while (waitpid(pid, NULL, 0) < 0 && errno == EINTR) {}
    return 0;
}
static int paths(const struct cold *c) { for (int k = 0; k < c->np; k++) if (path_open(&c->p[k])) return 1; return 0; }
static int visit(struct fn *f, uint32_t esp) {
    struct cold *c = f->cold;
    if (g_child) {
        if (g_way && f == g_way->to->f) {   /* there: everything back to normal */
            g_way->hit++; g_way = NULL;
            while (g_nundo) { g_nundo--; memcpy((void *)(uintptr_t)g_undo[g_nundo].at, g_undo[g_nundo].b, 7); }
        }
        if (c->only || g_tests >= 24 || !nest_open(c)) return 0;
        setitimer(ITIMER_REAL, &(struct itimerval){0}, NULL);
        if (natural(f, esp)) return 1;
        setitimer(ITIMER_REAL, &(struct itimerval){ .it_value = { 0, 700000 } }, NULL);
        return 0;
    }
    if (!c->only && natural(f, esp)) return 1;
    for (int k = 0; k < 3; k++) if (drive(f, c, esp, 0)) return 1;
    return 0;
}
static void done(void);
static volatile sig_atomic_t g_stop; static void on_term(int s) { g_stop = 1; }
/* the game has more threads, which would go on between one fork and the next: everything is tested in a copy that only has this one */
static int freeze(void) {
    fflush(NULL); static uint32_t n; pid_t pid = fork(); g_x ^= 0x9e3779b9u * ++n; if (!g_x) g_x = 1;
    if (pid > 0) while (waitpid(pid, NULL, 0) < 0 && errno == EINTR) {}
    return !pid;
}
static uint32_t cold_site(struct fn *f, uint32_t esp) {
    if (g_stop) { ylog("cold: stopped in wave %d", g_wave); det_trace_flush(); done(); fflush(NULL); _exit(0); }
    uint32_t call = ++f->calls; static int ready;
    if (!ready++) for (int i = 0; i < g_ncold; i++) for (int k = 0; k < g_cold[i].nb; k++) g_cold[i].b0[k] = GAME_VAR(uint8_t, g_cold[i].b[k]);
    if (f->h->addr == EVENT_POST && g_wave < WAVES && ++g_events >= g_skip) {
        static uint32_t step; if (!step) step = getenv("YGO_COLD_STEP") ? strtoul(getenv("YGO_COLD_STEP"), NULL, 0) : 40;
        g_skip = g_events + step; g_wave++;
        int tried = 0, all = 0, tests = 0; for (int i = 0; i < g_ncold; i++) if (!g_cold[i].only) tests += g_cold[i].tries, tried += g_cold[i].ok > 7, all += g_cold[i].ok > 7 && !g_cold[i].left;
        ylog("cold: wave %d after %d tests, %d functions ran, %d of them all of it", g_wave, tests, tried, all);
        for (int i = 0; i < g_nfn; i++) g_fn[i].next = g_fn[i].calls + 1, g_fn[i].checked = 0;
        for (int i = 0; i < g_ncold; i++) g_cold[i].now = 0;
    }
    if (!g_wave || call < f->next) return f->orig;
    if (g_explore && !g_fake) { g_fake = (uint32_t)(uintptr_t)ymalloc_aligned(FAKES * FAKE_SIZE, 4096); memset((void *)(uintptr_t)g_fake, 0, FAKES * FAKE_SIZE); }
    f->next = ++f->checked < 6 ? call + 1 : call + (call >> 2 < f->checked * 4u ? call >> 2 : f->checked * 4u);
    int key = f->conv * 64 + f->nargs, left = 0, here = f->cold && (nest_open(f->cold) || paths(f->cold)); static uint32_t swept;
    for (int i = 0; i < g_ncold; i++) left += cold_open(&g_cold[i]) || (g_cold[i].f && !g_cold[i].f->calls && paths(&g_cold[i]));
    if (!left && g_wave == WAVES) { ylog("cold: all done after %u tests", swept); det_trace_flush(); fflush(NULL); _exit(0); }
    if (!(left || here) || !freeze()) { swept += left > 0; return f->orig; }
    if (here && visit(f, esp)) return g_goto;
    for (int round = 0; round < 2; round++) {   /* one that takes the same arguments, then any that fits */
        struct cold *best = NULL;
        for (int i = 0; i < g_ncold; i++) {
            struct cold *c = &g_cold[i]; if (!cold_open(c)) continue;
            if (!round && c->key != key) continue;
            if (!best || c->now < best->now) best = c;
        }
        if (!best) continue;
        if (cold_test(f, best, esp)) return g_goto;
    }
    for (int round = 0; round < 2; round++) {   /* ways that start at a function nobody calls */
        struct cold *best = NULL;
        for (int i = 0; i < g_ncold; i++) {
            struct cold *c = &g_cold[i]; if (!c->np || !c->f || c->f->calls) continue;
            if (paths(c) && (!best || c->now < best->now)) best = c;
        }
        if (best && drive(f, best, esp, 1)) return g_goto;
    }
    _exit(0);
}
static struct cold *cold_at(uint32_t a) { for (int i = 0; i < g_ncold; i++) if (g_cold[i].addr == a) return &g_cold[i]; return NULL; }
static void cold_load(const char *in) {
    FILE *f = fopen(in, "r"); if (!f) yfatal("cannot read %s", in);
    g_skip = getenv("YGO_COLD_SKIP") ? strtoul(getenv("YGO_COLD_SKIP"), NULL, 0) : 40;
    g_arena = mmap(NULL, ARENA, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0); if (g_arena == MAP_FAILED) yfatal("check: no shared memory");
    signal(SIGTERM, on_term);
    g_cold = shared(MAXC * sizeof *g_cold); g_hit = shared(4 * MAXB); g_sol = shared(sizeof *g_sol); g_pops = shared(sizeof *g_pops); g_deaths = shared(8 * sizeof *g_deaths); g_varied = getenv("YGO_VARY") ? atoi(getenv("YGO_VARY")) : 0; g_explore = getenv("YGO_EXPLORE") ? atoi(getenv("YGO_EXPLORE")) : 60; g_why = getenv("YGO_STUCK") != NULL; int fd = fcntl(2, F_DUPFD, 300); if (fd > 0) g_log = fd;
    static char line[1 << 20]; static uint32_t b[MAXB], w[1024]; static struct path way[256];
    while (g_ncold < MAXC && fgets(line, sizeof line, f)) {
        struct cold *c = &g_cold[g_ncold++]; char *s = strtok(line, " \n"); if (!s) { g_ncold--; continue; }
        c->only = *s == 'd'; c->addr = strtoul(s + c->only, NULL, 16);
        while ((s = strtok(NULL, " \n"))) {
            char *e; uint32_t a = strtoul(s + 1, &e, 16), z = *e == '/' ? strtoul(e + 1, NULL, 16) : 4;
            if (*s == 'r' && c->nr < 8 && sscanf(s + 1, "%u/%x/%x", &c->r[c->nr].i, &c->r[c->nr].lo, &c->r[c->nr].hi) == 3 && c->r[c->nr].hi > c->r[c->nr].lo) c->nr++;
            if (*s == 'b' && c->nb < MAXB) b[c->nb++] = a;
            if (*s == 'n') { c->f = shared(sizeof *c->f); c->f->orig = c->addr; c->f->nargs = a; c->f->conv = CONV_THIS; }
            if (*s == 'c' && c->nk < 32) c->k[c->nk++] = a;
            if (*s == 'f' && c->nf < 32) c->fld[c->nf].at = a, c->fld[c->nf++].size = z;
            if (*s == 'g' && c->ng < 32) c->g[c->ng].at = a, c->g[c->ng++].size = z;
            if (*s == 'p' && c->np < 256) {
                int n = 0;
                while (*e && n < 512) { uint32_t at = strtoul(e + 1, &e, 16); w[2 * n] = at; w[2 * n + 1] = *e == '+' ? 1 : *e == '-' ? 0 : strtoul(e + 1, &e, 16); n++; if (*e == '+' || *e == '-') e++; }
                way[c->np] = (struct path){ a, n, 0, 0, shared(n * 8 + 8), NULL }; memcpy(way[c->np++].at, w, n * 8);
            }
            if ((*s == 'v' || *s == 'o') && c->nv < 12) {
                int n = 0; e = strchr(s, '/'); c->v[c->nv].base = a; c->v[c->nv].global = *s == 'o';
                for (; e && n < 6; e = strchr(e, '/')) c->v[c->nv].off[n++] = strtoul(e + 1, &e, 16);
                c->v[c->nv++].n = n; if (*s == 'o') continue;
                int i = 0; while (i < g_nobj && g_obj[i].v < a) i++;
                if (g_nobj < 4096 && (i == g_nobj || g_obj[i].v != a)) { memmove(&g_obj[i + 1], &g_obj[i], (g_nobj - i) * sizeof *g_obj); memset(&g_obj[i], 0, sizeof *g_obj); g_obj[i].v = a; g_nobj++; }
            }
        }
        c->left = c->nb; c->b = shared(c->nb * 4 + 4); memcpy(c->b, b, c->nb * 4); c->hit = shared(c->nb + 1); c->b0 = shared(c->nb + 1); c->state = shared(c->nb + 1); c->chit = shared(c->nb + 1); c->why = shared(c->nb + 1); if (!c->only) c->old = shared(OLD * sizeof *c->old); c->fl = shared(MAXF * sizeof *c->fl); c->rd = shared(MAXR * sizeof *c->rd);
        c->p = shared(c->np * sizeof *way + 4); memcpy(c->p, way, c->np * sizeof *way);
    }
    fclose(f);
    for (int i = 0; i < g_ncold; i++) for (int k = 0; k < g_cold[i].np; k++) {
        struct path *p = &g_cold[i].p[k]; if (!(p->to = cold_at(p->target))) yfatal("%s: %08x leads to %08x, which has no line", in, g_cold[i].addr, p->target);
    }
}

CDECLCALL uint32_t check_leave(uint32_t *regs) {   /* edx, ecx, eax, room for the address to go on at */
    uint32_t esp = (uint32_t)(uintptr_t)(regs + 4);
    struct rec r;
    if (!g_nrec) yfatal("check: a return nobody asked for");
    r = g_rec[--g_nrec];
    while (g_nrec && g_rec[g_nrec - 1].esp < esp) {   /* calls left by a longjmp or an exception */
        if (r.pid) { kill(r.pid, SIGKILL); waitpid(r.pid, NULL, 0); }
        r = g_rec[--g_nrec];
    }
    if (g_child) {
        while (g_npoke && g_poke[g_npoke - 1].rec >= g_nrec) {
            struct poke *p = &g_poke[--g_npoke]; struct iovec l = { &p->to, p->size }, w = { (void *)(uintptr_t)p->at, p->size }; if (p->rec == g_nrec) process_vm_writev(getpid(), &l, 1, &w, 1, 0);
        }
        if (r.set) { if (r.set == 1) regs[2] = r.eax; return r.ret; }
        if (g_scout) g_sol->ended = 1;
        if (!r.f) _exit(0);
        g_result.eax = regs[2]; g_result.edx = regs[0]; g_result.esp = esp;
        for (;;) raise(SIGSTOP);
    }
    struct fn *f = r.f; int st = 0;
    while (waitpid(r.pid, &st, WUNTRACED) < 0 && errno == EINTR) {}
    f->checked++;
    if (!WIFSTOPPED(st)) {
        f->bad++;
        fprintf(stderr, "CHECK %08x call %u %s %d\n", f->h->addr, r.call, WIFSIGNALED(st) && WTERMSIG(st) == SIGALRM ? "HANG" : "CRASH", WIFSIGNALED(st) ? WTERMSIG(st) : WEXITSTATUS(st));
        return r.ret;
    }
    uint32_t res[3];
    if (!peek(r.pid, (uint32_t)(uintptr_t)&g_result, res, sizeof res)) yfatal("check: cannot read the child");
    if (res[2] != esp) { f->bad++; fprintf(stderr, "CHECK %08x call %u STACK popped %d instead of %d\n", f->h->addr, r.call, (int)(res[2] - r.esp - 4), (int)(esp - r.esp - 4)); }
    compare_all(0, r.pid, r.esp + 4 + 4 * f->nargs);
    if (g_words) { f->bad++; fprintf(stderr, "CHECK %08x call %u MEM %d words:%s\n", f->h->addr, r.call, g_words, g_text); }
    if (f->isvoid != 1 && ((res[0] ^ regs[2]) & f->mask || (f->isvoid == RET64 && res[1] != regs[0]))) {
        if (f->eax++ < 2) fprintf(stderr, "CHECK %08x call %u EAX original %08x c %08x to %08x\n", f->h->addr, r.call, regs[2], res[0], r.ret);
    }
    kill(r.pid, SIGKILL); waitpid(r.pid, NULL, 0);
    return r.ret;
}
HOST_SIG(check_leave, CONV_CDECL, uint32_t, (uint32_t *regs));

static void done(void) {
    if (g_child) return;
    for (int i = 0; i < g_ncold; i++) {
        struct cold *c = &g_cold[i]; if (c->only) continue;
        fprintf(stderr, "COLDED %08x tries %d ok %d bad %d eax %d crash %d blocks %d/%d missed", c->addr, c->tries, c->ok, c->bad, c->eax, c->crash, c->nb - c->left, c->nb);
        for (int k = 0; k < c->nb; k++) if (!c->hit[k] && !c->chit[k]) fprintf(stderr, " %x%s", c->b[k], c->state[k] == 1 ? "~" : c->state[k] ? "+" : "");
        if (c->ptr) fputs(" !ptr", stderr);
        if (c->vruns) { int n = 0; for (int k = 0; k < c->nrd; k++) n += c->rd[k].ok > 0; fprintf(stderr, " =%d/%d/%d/%d", c->vok, c->vbad, n, c->nrd); }
        for (int k = 0; k < c->nfl; k++) if (!c->fl[k].call && c->fl[k].seen < 3 && !c->fl[k].dead) fprintf(stderr, " ?%x", c->fl[k].at);
        fputc('\n', stderr);
        if (g_why) { fprintf(stderr, "WHY %08x", c->addr); for (int k = 0; k < c->nb; k++) if (!c->hit[k]) fprintf(stderr, " %x:%d%s", c->b[k], c->state[k] | c->why[k] << 2, c->chit[k] ? "!" : ""); fputc('\n', stderr); }   /* 1 can't be, 2 might, 4 leads that couldn't be used, 8 crashed, 16 went elsewhere */
    }
    g_ncold = 0;
    for (int i = 0; i < g_nfn; i++)
        if (g_fn[i].calls) fprintf(stderr, "CHECKED %08x calls %u checked %d bad %d eax %d\n", g_fn[i].h->addr, g_fn[i].calls, g_fn[i].checked, g_fn[i].bad, g_fn[i].eax);
    g_nfn = 0;
}
void check_done(void) { if (g_checking) done(); }
void check_init(void) {
    if (!getenv("YGO_CHECK") || g_interp) return;
    g_checking = 1; g_step = getenv("YGO_CHECK_ALL") ? strtoul(getenv("YGO_CHECK_ALL"), NULL, 0) : 0; g_max = atoi(getenv("YGO_CHECK")); if (g_max < 1) g_max = 12;
    if (getenv("YGO_COLD")) cold_load(getenv("YGO_COLD"));
    g_fn = (malloc)(8192 * sizeof *g_fn);
    g_code = mmap(NULL, 8192 * 32, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (g_code == MAP_FAILED) yfatal("check: no memory for code");
    /* sub esp, 4; push eax, ecx, edx, esp; call check_leave; add esp, 4; mov [esp+12], eax; pop edx, ecx, eax; ret */
    static const uint8_t a[] = { 0x83, 0xec, 4, 0x50, 0x51, 0x52, 0x54, 0xe8 }, b[] = { 0x83, 0xc4, 4, 0x89, 0x44, 0x24, 12, 0x5a, 0x59, 0x58, 0xc3 };
    uint8_t *p = g_code0 = g_code; g_leave = (uint32_t)(uintptr_t)p;
    memcpy(p, a, sizeof a); p += sizeof a;
    uint32_t rel = thunk_of(check_leave, "check_leave") - ((uint32_t)(uintptr_t)p + 4); memcpy(p, &rel, 4); p += 4;
    memcpy(p, b, sizeof b); p += sizeof b;
    /* functions that do nothing: mov eax, [g_skipval]; ret 4N */
    p = (uint8_t *)(((uintptr_t)p + 15) & ~15u); g_skipped = (uint32_t)(uintptr_t)p; uint32_t v = (uint32_t)(uintptr_t)&g_skipval;
    for (int i = 0; i < DUMMIES; i++, p += 8) { p[0] = 0xa1; memcpy(p + 1, &v, 4); p[5] = 0xc2; p[6] = 4 * i; p[7] = 0; }
    /* and that only say they were called: push ecx, edx; lea eax, [esp+8]; push eax; push i; call check_dummy; add esp, 8; pop edx, ecx; ret 4N */
    p = (uint8_t *)(((uintptr_t)p + 31) & ~31u); g_dummy = (uint32_t)(uintptr_t)p;
    static const uint8_t e[] = { 0x51, 0x52, 0x8d, 0x44, 0x24, 8, 0x50, 0x6a, 0, 0xe8, 0, 0, 0, 0, 0x83, 0xc4, 8, 0x5a, 0x59, 0xc2, 0, 0 };
    for (int i = 0; i < DUMMIES; i++, p += DUMMY_SIZE) { memcpy(p, e, sizeof e); p[8] = i; p[20] = i * 4; rel = thunk_of(check_dummy, "check_dummy") - ((uint32_t)(uintptr_t)p + 14); memcpy(p + 10, &rel, 4); }
    g_code = p;
    if (g_cold) for (uint32_t a = 0x5da000; a < 0x5da800; a += 4) GAME_VAR(uint32_t, a) = check_wrap(GAME_VAR(uint32_t, a));
}
/* what the entry of h should jump to, given ways to go on in the original and in the C version */
uint32_t check_stub(const struct ygo_hook *h, uint32_t orig, uint32_t c) {
    struct fn *f = &g_fn[g_nfn]; memset(f, 0, sizeof *f);
    f->h = h; f->orig = orig; f->c = c; f->next = 1;
    int conv; thunk_sig(h->fn, &f->nargs, &f->isvoid, &conv); f->conv = conv; f->mask = thunk_retmask(h->fn);
    f->nargs -= conv == CONV_THIS ? 1 : conv == CONV_FAST ? 2 : 0; if (f->nargs < 0) f->nargs = 0;
    for (int i = 0; i < g_ncold; i++) if (g_cold[i].addr == h->addr) { f->cold = &g_cold[i]; g_cold[i].f = f; g_cold[i].key = conv * 64 + f->nargs; }
    /* push eax, ecx, edx; lea eax, [esp+12]; push eax; push idx; call check_enter; add esp, 8; xchg eax, [esp+8]; pop edx, ecx; ret */
    static const uint8_t a[] = { 0x50, 0x51, 0x52, 0x8d, 0x44, 0x24, 12, 0x50, 0x68 }, b[] = { 0x83, 0xc4, 8, 0x87, 0x44, 0x24, 8, 0x5a, 0x59, 0xc3 };
    uint8_t *p = g_code, *s = p; uint32_t idx = g_nfn++;
    memcpy(p, a, sizeof a); p += sizeof a; memcpy(p, &idx, 4); p += 4; *p++ = 0xe8;
    uint32_t rel = thunk_of(check_enter, "check_enter") - ((uint32_t)(uintptr_t)p + 4); memcpy(p, &rel, 4); p += 4;
    memcpy(p, b, sizeof b); p += sizeof b;
    g_code = p;
    return (uint32_t)(uintptr_t)s;
}
/* what the game imports goes through the tester too, for solve.c */
uint32_t check_wrap(uint32_t a) {
    uint32_t i = (a - THUNK_BASE) / THUNK_SIZE; static uint32_t to[THUNK_MAX]; if (!g_cold || a < THUNK_BASE || (int)i >= g_nthunks || (a & (THUNK_SIZE - 1)) || !g_thunks[i].fn || g_nfn > 8000) return a;
    if (!to[i]) {
        struct ygo_hook *h = (malloc)(sizeof *h); *h = (struct ygo_hook){ 0, g_thunks[i].fn, g_thunks[i].name };
        h->addr = to[i] = check_stub(h, a, a); g_fn[g_nfn - 1].import = 1;
    }
    return to[i];
}
#else
uint32_t check_wrap(uint32_t a) { return a; }
void check_init(void) {}
void check_done(void) {}
#endif
