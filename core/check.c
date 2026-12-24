/* YGO_CHECK=N: checks C versions against the original code call by call. At chosen calls of each hooked function (up to
 * N each) the process forks: the child runs the C version, the parent the original, and when both have returned
 * their memory and results are compared. The game itself only ever runs the original, so a wrong function can't
 * derail the run and one replay checks everything it reaches. Needs YGO_DET and YGO_CLEAN_STACK. */
#define _GNU_SOURCE
#include "win.h"
#include "../decomp/decomp.h"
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
struct fn { const struct ygo_hook *h; uint32_t orig, c, calls, next; int nargs, isvoid, checked, bad, eax, conv; struct cold *cold; };
static struct fn *g_fn; static int g_nfn, g_max, g_child;
struct rec { struct fn *f; uint32_t ret, esp, call; pid_t pid; };
static __thread struct rec g_rec[512]; static __thread int g_nrec;
static struct { uint32_t eax, edx, esp; } g_result;   /* the child's, read by the parent */
static uint8_t *g_code; static uint32_t g_leave;

/* YGO_COLD=FILE: also tests functions the replay never calls. FILE (from tools/decomp/coldlist.py) has a line per function:
 * its address, then bBLOCK.. vVTABLE.. (objects to call it on), cCONSTANT.. fOFFSET/SIZE.. gGLOBAL/SIZE.. (what it looks at, to
 * vary its input) and rI/LO/HI to keep stack argument I (from 0) in LO <= x < HI, all hex. At calls of other hooked functions
 * two children call an untested one with that call's arguments, one the original and one the C version, and are compared.
 * pTARGET:AT+,AT-,AT>TO.. is a way from this function down to an untested one: branches to take, not to take and jumps to
 * redirect. A child goes that way, and TARGET is tested when it gets there, with arguments the game itself made.
 * Lines that start with "d" only have such ways, and nARGS for one that has no C version. */
struct path { uint32_t target; int n, tries, hit; uint32_t *at; struct cold *to; };
struct cold {
    uint32_t addr; struct fn *f; int only, key, nb, left, nv, tries, ntries, nweak, ok, nok, bad, eax, crash, now, hang; uint32_t *b; uint8_t *hit, *b0;
    struct { uint32_t base; int global, n; uint32_t off[6]; } v[12];
    int nr; struct { uint32_t i, lo, hi; } r[8];
    int nk, nf, ng, np; uint32_t k[32]; struct { uint32_t at, size; } fld[32], g[32]; struct path *p;
};
#define MAXC 8192
static struct cold *g_cold; static int g_ncold; static uint32_t g_skip, g_events; static int g_wave;
#define WAVES 6   /* moments in the duel, YGO_COLD_STEP game events apart, the first after YGO_COLD_SKIP */
#define EVENT_POST 0x5b9170
#define MAXB 4096
static uint8_t *g_hit; static struct cold *g_lvl[4]; static int g_nlvl;   /* originals running with their blocks trapped, in this child and the ones it came from */
static int g_nest, g_weak, g_tests, g_log = 2; static struct path *g_way; static struct { uint32_t at; uint8_t b[7]; } g_undo[512]; static int g_nundo;
static uint8_t *g_arena; static uint32_t g_used;   /* shared with the children */
#define ARENA (48u << 20)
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
static uint32_t cold_site(struct fn *f, uint32_t esp), g_goto; static int visit(struct fn *f, uint32_t esp);
CDECLCALL uint32_t check_enter(uint32_t idx, uint32_t esp) {
    struct fn *f = &g_fn[idx];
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

static uint8_t g_buf[4096], g_buf0[4096];
static int peek(pid_t pid, uint32_t at, void *to, size_t n) {
    struct iovec l = { to, n }, r = { (void *)(uintptr_t)at, n };
    return process_vm_readv(pid, &l, 1, &r, 1, 0) == (ssize_t)n;
}
static int g_shown, g_words; static char g_text[600];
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
            if (x == c) continue;
            g_words++;
            if (g_shown++ < 5) snprintf(g_text + strlen(g_text), sizeof g_text - strlen(g_text), " %08x original %08x c %08x,", a + i, x, c);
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
    signal(SIGTRAP, SIG_DFL);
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
struct poke { uint32_t at, size, to; };
static const uint16_t g_top[] = { 2, 4, 16, 80, 256, 4096 };
static uint32_t pick(struct cold *c) {
    uint32_t r = rnd() % 5;
    if (r < 3 && c->nk) { uint32_t k = c->k[rnd() % c->nk]; return r ? k + (rnd() & 1 ? rnd() % 3 - 1 : 0) : k && k < 0x10000 ? rnd() % (k + 2) : k; }
    return r == 3 ? rnd() & 1 : rnd() % g_top[rnd() % 6];
}
/* small numbers in what the function will look at */
static int vary(struct cold *c, const uint32_t *arg, int n, uint32_t ecx, struct poke *to) {
    int np = 0;
    for (int tries = 1 + rnd() % 6; tries--;) {
        uint32_t at, size, now = 0;
        if (c->ng && (!c->nf || (rnd() & 1))) { int i = rnd() % c->ng; at = c->g[i].at; size = c->g[i].size; }
        else if (c->nf) {
            int i = rnd() % (n + 1), j = rnd() % c->nf; at = i == n ? ecx : arg[i]; if (at < 0x10000) continue;
            if (!(rnd() % 3)) { uint32_t q; if (peek(getpid(), at + c->fld[j].at, &q, 4) && q > 0x10000) at = q, j = rnd() % c->nf; }
            at += c->fld[j].at; size = c->fld[j].size;
        } else break;
        if (at < 0x5f0000 || (at >= 0x00b00000 && at < 0x00d00000) || !peek(getpid(), at, &now, size)) continue;
        if (now >= 0x10000 && now < 0xffff0000 && rnd() % 8) continue;
        to[np++] = (struct poke){ at, size, pick(c) };
    }
    return np;
}
/* the original and the C version of c with these arguments, in two children (returns 1 there, with g_goto set) */
static int cold_run(struct fn *site, struct cold *c, uint32_t esp, const uint32_t *arg, int n, uint32_t ecx, uint32_t edx, const struct poke *pk, int npk) {
    struct fn *f = c->f; uint8_t *hit = g_hit + MAXB * g_nlvl; memset(hit, 0, MAXB); g_tests++;
    pid_t pid[2];
    for (int k = 0; k < 2; k++) {
        pid[k] = split(k ? 2500 : 500);
        if (pid[k] < 0) { if (k) { kill(pid[0], SIGKILL); waitpid(pid[0], NULL, 0); } return 0; }
        if (pid[k]) continue;
        for (int i = 0; i < npk; i++) { struct iovec l = { (void *)&pk[i].to, pk[i].size }, r = { (void *)(uintptr_t)pk[i].at, pk[i].size }; process_vm_writev(getpid(), &l, 1, &r, 1, 0); }
        for (int i = 0; i < n; i++) GAME_VAR(uint32_t, esp + 4 + 4 * i) = arg[i];
        GAME_VAR(uint32_t, esp - 8) = ecx; GAME_VAR(uint32_t, esp - 12) = edx;
        if (!k && c->nb) {
            g_lvl[g_nlvl++] = c;
            struct sigaction sa = {0}; sa.sa_sigaction = block_trap; sa.sa_flags = SA_SIGINFO | SA_ONSTACK | SA_NODEFER; sigaction(SIGTRAP, &sa, NULL);
            for (int i = 0; i < c->nb; i++) GAME_VAR(uint8_t, c->b[i]) = 0xcc;
        }
        if (!k && g_nlvl < 3) { g_nest = g_weak = 1; g_tests = 0; g_way = NULL; }
        g_rec[g_nrec++] = (struct rec){ f, GAME_VAR(uint32_t, esp), esp, c->tries, 0 };
        GAME_VAR(uint32_t, esp) = g_leave;
        g_goto = k ? f->c : f->orig;
        return 1;
    }
    int st[2] = {0};
    for (int k = 0; k < 2; k++) while (waitpid(pid[k], &st[k], WUNTRACED) < 0 && errno == EINTR) {}
    char why[900] = ""; int isbad = 0;
    if (!WIFSTOPPED(st[0])) { c->crash++; c->hang += !died(st[0]); }   /* these arguments are no good */
    else {
        for (int i = 0; i < c->nb; i++) if (hit[i] && !c->hit[i]) { c->hit[i] = 1; c->left--; }
        if (!WIFSTOPPED(st[1])) { isbad = 1; snprintf(why, sizeof why, "%s %d", died(st[1]) ? "CRASH" : "HANG", WIFSIGNALED(st[1]) ? WTERMSIG(st[1]) : WEXITSTATUS(st[1])); }
        else {
            uint32_t a[3], b[3];
            if (!peek(pid[0], (uint32_t)(uintptr_t)&g_result, a, sizeof a) || !peek(pid[1], (uint32_t)(uintptr_t)&g_result, b, sizeof b)) yfatal("check: cannot read the child");
            compare_all(pid[0], pid[1], esp + 4 + 4 * f->nargs);
            if (a[2] != b[2]) { isbad = 1; snprintf(why, sizeof why, "STACK popped %d instead of %d", (int)(b[2] - esp - 4), (int)(a[2] - esp - 4)); }
            else if (g_words) { isbad = 1; snprintf(why, sizeof why, "MEM %d words:%s", g_words, g_text); }
            else if (f->isvoid != 1 && (a[0] != b[0] || (f->isvoid == RET64 && a[1] != b[1]))) { if (c->eax++ < 2) snprintf(why, sizeof why, "EAX original %08x c %08x", a[0], b[0]); }
            else c->ok++;
        }
        if (isbad) c->bad++;
        if (*why && c->bad <= 4) {
            char l[2000]; int m = snprintf(l, sizeof l, "COLD %08x try %d %s | from %08x ecx %08x edx %08x args", c->addr, c->tries, why, site->h->addr, ecx, edx);
            for (int i = 0; i < n; i++) m += snprintf(l + m, sizeof l - m, " %x", arg[i]);
            for (int i = 0; i < npk; i++) m += snprintf(l + m, sizeof l - m, "%s %x=%x", i ? "" : " with", pk[i].at, pk[i].to);
            l[m++] = '\n'; if (write(g_log, l, m) < 0) {}
        }
    }
    for (int k = 0; k < 2; k++) { kill(pid[k], SIGKILL); waitpid(pid[k], NULL, 0); }
    return 0;
}
static int limit(struct cold *c, uint32_t *arg, int n, int changed) {
    for (int i = 0; i < c->nr; i++) if (c->r[i].i < 32 && arg[c->r[i].i] - c->r[i].lo >= c->r[i].hi - c->r[i].lo) { if (!changed) return 0; arg[c->r[i].i] = c->r[i].lo + rnd() % (c->r[i].hi - c->r[i].lo); }
    for (int i = 0; i < n; i++) if (arg[i] >= 0x00b00000 && arg[i] < 0x00d00000) arg[i] = 0;   /* leftovers that point into our own stubs */
    return 1;
}
/* arguments for a forced call of c, from a call of site */
static int make_args(struct fn *site, struct cold *c, uint32_t esp, uint32_t *arg, uint32_t *ecx, int change) {
    struct fn *f = c->f; uint32_t ob = 0; int n = f->nargs < 32 ? f->nargs : 32;
    *ecx = GAME_VAR(uint32_t, esp - 8);
    for (int i = 0; i < n; i++) arg[i] = GAME_VAR(uint32_t, esp + 4 + 4 * i);
    if (f->conv == CONV_THIS && (c->key != site->conv * 64 + site->nargs || (rnd() & 1)) && (ob = object_for(c))) *ecx = ob;
    for (int i = site->nargs; i < n; i++) if (rnd() % 4) arg[i] = rnd() % 3 ? pick(c) : esp + 4096 + rnd() % 256 * 4;
    if (change) for (int i = 0; i < n; i++) if (arg[i] < 0x10000 && (rnd() & 1)) arg[i] = pick(c);
    limit(c, arg, n, 1);
    return n;
}
static int cold_test(struct fn *site, struct cold *c, uint32_t esp) {
    uint32_t arg[32], ecx; int change = c->tries++ % 3, n = make_args(site, c, esp, arg, &ecx, change); c->now++;
    struct poke pk[8]; int npk = change == 2 ? vary(c, arg, n, ecx, pk) : 0;
    return cold_run(site, c, esp, arg, n, ecx, GAME_VAR(uint32_t, esp - 12), pk, npk);
}
static int usable(const struct cold *c) { return c->f && !c->only && c->bad < 4 && (c->hang < 5 || c->ok) && (c->left || c->ok < 16); }
static int cold_open(const struct cold *c) { return usable(c) && c->now < (g_max + WAVES - 1) / WAVES * (c->crash * 2 > c->tries ? 4 : 2); }
static int nest_open(const struct cold *c) { return usable(c) && c->ntries < 2 * g_max; }
/* a call the game made itself, or a child on its way somewhere: tests the function with these arguments */
static int natural(struct fn *f, uint32_t esp) {
    struct cold *c = f->cold; uint32_t arg[32]; int n = f->nargs < 32 ? f->nargs : 32;
    for (int round = 0; round < 3 && nest_open(c); round++) {
        if (g_weak && (c->nok || round || c->nweak++ >= 8)) return 0;
        if (round && !c->left) return 0;
        for (int i = 0; i < n; i++) arg[i] = GAME_VAR(uint32_t, esp + 4 + 4 * i);
        uint32_t ecx = GAME_VAR(uint32_t, esp - 8), edx = GAME_VAR(uint32_t, esp - 12);
        if (round) for (int i = 0; i < n; i++) if (arg[i] < 0x10000 && !(rnd() % 3)) arg[i] = pick(c);
        if (!limit(c, arg, n, round)) continue;
        struct poke pk[8]; int npk = round ? vary(c, arg, n, ecx, pk) : 0, was = c->ok;
        c->tries++; c->ntries += !g_weak;
        if (cold_run(f, c, esp, arg, n, ecx, edx, pk, npk)) return 1;
        c->nok += c->ok - was;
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
    uint32_t arg[32], ecx; int n = forced ? make_args(site, c, esp, arg, &ecx, rnd() & 1) : 0;
    pid_t pid = split(700); if (pid < 0) return 0;
    if (!pid) {
        for (int i = 0; i < n; i++) GAME_VAR(uint32_t, esp + 4 + 4 * i) = arg[i];
        if (forced) GAME_VAR(uint32_t, esp - 8) = ecx;
        for (int i = 0; i < best->n; i++) force(best->at[2 * i], best->at[2 * i + 1]);
        g_nest = 1; g_weak = 0; g_tests = 0; g_way = best;
        g_rec[g_nrec++] = (struct rec){ NULL, GAME_VAR(uint32_t, esp), esp, 0, 0 };
        GAME_VAR(uint32_t, esp) = g_leave; g_goto = c->f->orig;
        return 1;
    }
    while (waitpid(pid, NULL, 0) < 0 && errno == EINTR) {}
    return 0;
}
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
    if (f->cold && visit(f, esp)) return g_goto;
    f->next = ++f->checked < 6 ? call + 1 : call + (call >> 2 < f->checked * 4u ? call >> 2 : f->checked * 4u);
    static uint32_t swept; int left = 0, key = f->conv * 64 + f->nargs;
    for (int round = 0; round < 2; round++) {   /* one that takes the same arguments, then any that fits */
        struct cold *best = NULL;
        for (int i = 0; i < g_ncold; i++) {
            struct cold *c = &g_cold[i]; if (!cold_open(c)) continue;
            left++;
            if (!round && c->key != key) continue;
            if (!best || c->now < best->now) best = c;
        }
        if (!best) continue;
        if (cold_test(f, best, esp)) return g_goto;
        swept++;
    }
    for (int round = 0; round < 2; round++) {   /* ways that start at a function nobody calls */
        struct cold *best = NULL;
        for (int i = 0; i < g_ncold; i++) {
            struct cold *c = &g_cold[i]; if (!c->np || !c->f || c->f->calls) continue;
            int any = 0; for (int k = 0; k < c->np && !any; k++) any = path_open(&c->p[k]);
            if (!any) continue;
            left++; if (!best || c->now < best->now) best = c;
        }
        if (best && drive(f, best, esp, 1)) return g_goto;
    }
    if (!left && g_wave == WAVES) { ylog("cold: all done after %u tests", swept); det_trace_flush(); fflush(NULL); _exit(0); }
    return f->orig;
}
static struct cold *cold_at(uint32_t a) { for (int i = 0; i < g_ncold; i++) if (g_cold[i].addr == a) return &g_cold[i]; return NULL; }
static void cold_load(const char *in) {
    FILE *f = fopen(in, "r"); if (!f) yfatal("cannot read %s", in);
    g_skip = getenv("YGO_COLD_SKIP") ? strtoul(getenv("YGO_COLD_SKIP"), NULL, 0) : 40;
    g_arena = mmap(NULL, ARENA, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0); if (g_arena == MAP_FAILED) yfatal("check: no shared memory");
    signal(SIGTERM, on_term);
    g_cold = shared(MAXC * sizeof *g_cold); g_hit = shared(4 * MAXB); int fd = fcntl(2, F_DUPFD, 300); if (fd > 0) g_log = fd;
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
        c->left = c->nb; c->b = shared(c->nb * 4 + 4); memcpy(c->b, b, c->nb * 4); c->hit = shared(c->nb + 1); c->b0 = shared(c->nb + 1);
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
    if (f->isvoid != 1 && (res[0] != regs[2] || (f->isvoid == RET64 && res[1] != regs[0]))) {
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
        for (int k = 0; k < c->nb; k++) if (!c->hit[k]) fprintf(stderr, " %x", c->b[k]);
        fputc('\n', stderr);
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
    uint8_t *p = g_code; g_leave = (uint32_t)(uintptr_t)p;
    memcpy(p, a, sizeof a); p += sizeof a;
    uint32_t rel = thunk_of(check_leave, "check_leave") - ((uint32_t)(uintptr_t)p + 4); memcpy(p, &rel, 4); p += 4;
    memcpy(p, b, sizeof b); p += sizeof b;
    g_code = p;
}
/* what the entry of h should jump to, given ways to go on in the original and in the C version */
uint32_t check_stub(const struct ygo_hook *h, uint32_t orig, uint32_t c) {
    struct fn *f = &g_fn[g_nfn]; memset(f, 0, sizeof *f);
    f->h = h; f->orig = orig; f->c = c; f->next = 1;
    int conv; thunk_sig(h->fn, &f->nargs, &f->isvoid, &conv); f->conv = conv;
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
#else
void check_init(void) {}
void check_done(void) {}
#endif
