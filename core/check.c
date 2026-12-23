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
#include <sys/uio.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

int g_checking; static uint32_t g_step;   /* YGO_CHECK_ALL=N: every one of the first 3N calls */
#ifdef __i386__
struct fn { const struct ygo_hook *h; uint32_t orig, c, calls, next; int nargs, isvoid, checked, bad, eax; };
static struct fn *g_fn; static int g_nfn, g_max, g_child;
struct rec { struct fn *f; uint32_t ret, esp, call; pid_t pid; };
static __thread struct rec g_rec[512]; static __thread int g_nrec;
static struct { uint32_t eax, edx, esp; } g_result;   /* the child's, read by the parent */
static uint8_t *g_code; static uint32_t g_leave;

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
CDECLCALL uint32_t check_enter(uint32_t idx, uint32_t esp) {
    struct fn *f = &g_fn[idx];
    if (g_child || g_nrec == 512) return f->orig;
    uint32_t call = ++f->calls;
    if (call != f->next || f->checked >= g_max || f->bad >= 3) return f->orig;
    f->next = call < 6 || call / 3 < g_step ? call + 1 : call + call / 3;
    fflush(NULL);
    int ready[2]; if (pipe(ready)) { ylog("check: no pipe"); return f->orig; }
    pid_t pid = fork();
    if (pid < 0) { ylog("check: cannot fork"); close(ready[0]); close(ready[1]); return f->orig; }
    if (!pid) {
        static const int sigs[] = { SIGSEGV, SIGILL, SIGFPE, SIGBUS, SIGTRAP, SIGABRT };
        for (size_t i = 0; i < sizeof sigs / sizeof *sigs; i++) signal(sigs[i], SIG_DFL);
        own_files(); alarm(10); g_child = 1; g_nrec = 0; det_trace_off();
        close(ready[0]); close(ready[1]);
    } else {   /* file positions are shared until the child has its own */
        char c; close(ready[1]);
        while (read(ready[0], &c, 1) < 0 && errno == EINTR) {}
        close(ready[0]);
    }
    g_rec[g_nrec++] = (struct rec){ f, GAME_VAR(uint32_t, esp), esp, call, pid };
    GAME_VAR(uint32_t, esp) = g_leave;
    return pid ? f->orig : f->c;
}
HOST_SIG(check_enter, CONV_CDECL, uint32_t, (uint32_t idx, uint32_t esp));

static uint8_t g_buf[1 << 20];
static int peek(pid_t pid, uint32_t at, void *to, size_t n) {
    struct iovec l = { to, n }, r = { (void *)(uintptr_t)at, n };
    return process_vm_readv(pid, &l, 1, &r, 1, 0) == (ssize_t)n;
}
static int g_shown, g_words; static char g_text[600];
static void compare(pid_t pid, uint32_t lo, uint32_t hi) {
    for (uint32_t a = lo & ~3u; a < hi; a += sizeof g_buf) {
        uint32_t n = hi - a < sizeof g_buf ? hi - a : sizeof g_buf;
        if (!peek(pid, a, g_buf, n)) { g_words++; snprintf(g_text, sizeof g_text, " cannot read the child at %08x: %s", a, strerror(errno)); return; }
        for (uint32_t k = 0; k < n; k += 4096) {
            uint32_t m = n - k < 4096 ? n - k : 4096;
            if (!memcmp(g_buf + k, (void *)(uintptr_t)(a + k), m)) continue;
            for (uint32_t i = k; i + 4 <= k + m; i += 4) {
                uint32_t o = GAME_VAR(uint32_t, a + i), c; memcpy(&c, g_buf + i, 4);
                if (o == c) continue;
                g_words++;
                if (g_shown++ < 5) snprintf(g_text + strlen(g_text), sizeof g_text - strlen(g_text), " %08x original %08x c %08x,", a + i, o, c);
            }
        }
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
    uint32_t res[3]; g_shown = g_words = 0; g_text[0] = 0;
    if (!peek(r.pid, (uint32_t)(uintptr_t)&g_result, res, sizeof res)) yfatal("check: cannot read the child");
    if (res[2] != esp) { f->bad++; fprintf(stderr, "CHECK %08x call %u STACK popped %d instead of %d\n", f->h->addr, r.call, (int)(res[2] - r.esp - 4), (int)(esp - r.esp - 4)); }
    uint8_t *lo, *hi; ymalloc_span(&lo, &hi);
    compare(r.pid, (uint32_t)(uintptr_t)lo, (uint32_t)(uintptr_t)hi);
    const void *p; size_t n;
    for (int i = 0; det_trace_data(i, &p, &n); i++) compare(r.pid, (uint32_t)(uintptr_t)p, (uint32_t)(uintptr_t)p + n);
    compare(r.pid, r.esp + 4 + 4 * f->nargs, (uint32_t)(uintptr_t)cur_teb()->stack_base);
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
    for (int i = 0; i < g_nfn; i++)
        if (g_fn[i].calls) fprintf(stderr, "CHECKED %08x calls %u checked %d bad %d eax %d\n", g_fn[i].h->addr, g_fn[i].calls, g_fn[i].checked, g_fn[i].bad, g_fn[i].eax);
    g_nfn = 0;
}
void check_done(void) { if (g_checking) done(); }
void check_init(void) {
    if (!getenv("YGO_CHECK") || g_interp) return;
    g_checking = 1; g_step = getenv("YGO_CHECK_ALL") ? strtoul(getenv("YGO_CHECK_ALL"), NULL, 0) : 0; g_max = atoi(getenv("YGO_CHECK")); if (g_max < 1) g_max = 12;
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
    int conv; thunk_sig(h->fn, &f->nargs, &f->isvoid, &conv);
    f->nargs -= conv == CONV_THIS ? 1 : conv == CONV_FAST ? 2 : 0; if (f->nargs < 0) f->nargs = 0;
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
