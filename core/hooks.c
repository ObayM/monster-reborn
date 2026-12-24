/* Installs decompiled functions over the originals (a jmp at each original entry point), and
 * one-shot int3 coverage tracing of original code. */
#define _GNU_SOURCE
#include "win.h"
#include "x86.h"
#include "../decomp/decomp.h"
#include <signal.h>
#include <sys/mman.h>
#include <sys/time.h>
#ifdef __i386__
#include <ucontext.h>
#endif
#undef calloc   /* coverage tables stay out of the hashed game heap */
#define calloc(a, b) mmap(NULL, (a) * (b), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0)

extern const struct ygo_hook __start_ygo_hooks[], __stop_ygo_hooks[];

/* YGO_HOOKS: unset/"all" = every decompiled function, "none", "only:a,b,..." or "skip:a,b,..." (hex addresses) */
static int listed(const char *list, uint32_t addr) {
    for (const char *p = list; *p;) {
        char *end; uint32_t v = strtoul(p, &end, 16);
        if (end == p) break;
        if (v == addr) return 1;
        p = *end == ',' ? end + 1 : end;
    }
    return 0;
}
uint32_t check_stub(const struct ygo_hook *h, uint32_t orig, uint32_t c);
static uint8_t g_hook_on[8192];
void *hook_fn(uint32_t addr) {
    for (const struct ygo_hook *h = __start_ygo_hooks; h < __stop_ygo_hooks; h++)
        if (h->addr == addr && g_hook_on[h - __start_ygo_hooks]) return h->fn;
    return NULL;
}
/* YGO_CLEAN_STACK=<list from tools/decomp/cleanlist.py>: the game copies stack slots it never wrote (MSVC's empty
 * allocator byte, struct padding), so a C version could only match by leaving the same leftovers behind. With this
 * on, every listed function, original or C, starts with the stack below it zeroed (and ecx, if it isn't an argument) */
#ifdef __i386__
#define CLEAN_EXTRA 64   /* pushes past the prologue */
static uint8_t *g_clean; static uint32_t g_clean_used; uint32_t g_clean_fill;   /* check.c has it filled with something else */
#define CLEAN_MAX (2 * 5400 * 96)   /* up to 0x00d00000, see check.c */
/* where addr's entry should jump: a stub that clears the stack and goes on at target, or if that's 0 in the original */
static uint32_t clean_stub(uint32_t addr, int ecx_free, uint32_t depth, uint32_t target) {
    if (!g_clean) {
        g_clean = mmap((void *)0x00c00000, CLEAN_MAX, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
        if (g_clean == MAP_FAILED) yfatal("cannot map the stack clearing stubs");
    }
    if (g_clean_used + 96 > CLEAN_MAX) yfatal("too many stack clearing stubs");
    uint8_t *s = g_clean + g_clean_used, *p = s;
    uint32_t bytes = ((depth + 3) & ~3u) + CLEAN_EXTRA, words = bytes / 4;
#define B(...) do { static const uint8_t b_[] = { __VA_ARGS__ }; memcpy(p, b_, sizeof b_); p += sizeof b_; } while (0)
#define D(v) do { uint32_t v_ = (v); memcpy(p, &v_, 4); p += 4; } while (0)
#define REL(t) D((t) - ((uint32_t)p + 4))
    if (ecx_free) B(0x31, 0xc9);                                 /* xor ecx, ecx */
    B(0x81, 0xec); D(bytes);                                     /* sub esp, bytes */
    B(0x50, 0x51, 0x57, 0x8d, 0x7c, 0x24, 0x0c, 0xb9); D(words); /* push eax, ecx, edi; lea edi, [esp+12]; mov ecx, words */
    B(0xa1); D((uint32_t)&g_clean_fill); B(0xf3, 0xab, 0x5f, 0x59, 0x58, 0x81, 0xc4); D(bytes);   /* mov eax, [g_clean_fill]; rep stosd; pop edi, ecx, eax; add esp, bytes */
    if (target) {   /* a leading push ecx leaves ecx in the slot it reserves */
        for (uint32_t i = 0; rd8(addr + i) == 0x51; i++) { B(0x89, 0x4c, 0x24); *p++ = (uint8_t)(-4 * (int)(i + 1)); }
        *p++ = 0xe9; REL(target);
    } else {
        uint32_t a = addr; struct dins i; int done = 0;
        while (a < addr + 5 && !done) {
            if (x86_decode(a, &i)) yfatal("cannot move the start of %08x", addr);
            uint32_t next = a + i.len;
            if (i.op == 0xe8) { *p++ = 0x68; D(next); *p++ = 0xe9; REL(next + i.imm); done = 1; }
            else if (i.op == 0xe9 || i.op == 0xeb) { *p++ = 0xe9; REL(next + (i.op == 0xeb ? (uint32_t)(int8_t)i.imm : i.imm)); done = 1; }
            else if (i.op >= 0x70 && i.op <= 0x7f) { *p++ = 0x0f; *p++ = i.op + 0x10; REL(next + (uint32_t)(int8_t)i.imm); }
            else if (i.op == 0x0f && i.op2 >= 0x80 && i.op2 <= 0x8f) { *p++ = 0x0f; *p++ = i.op2; REL(next + i.imm); }
            else { memcpy(p, (void *)(uintptr_t)a, i.len); p += i.len; }
            a = next;
        }
        if (!done) { *p++ = 0xe9; REL(a); }
    }
    if (p > s + 96) yfatal("stack clearing stub too long");
    g_clean_used += 96;
    return (uint32_t)s;
}
#undef B
#undef D
#undef REL
#endif
struct clean { uint32_t addr, depth; int ecx_free; };
static struct clean *g_cleans; static int g_ncleans;
static void clean_load(void) {
    const char *in = getenv("YGO_CLEAN_STACK");
    if (!in || !*in || g_interp) return;
    FILE *f = fopen(in, "r"); if (!f) yfatal("cannot read %s", in);
    g_cleans = (malloc)(8192 * sizeof *g_cleans);
    struct clean c;
    while (g_ncleans < 8192 && fscanf(f, "%x %d", &c.addr, &c.ecx_free) == 2) { c.depth = x86_frame_depth(c.addr); g_cleans[g_ncleans++] = c; }
    fclose(f);
}
static struct clean *clean_find(uint32_t a) {
    for (int i = 0; i < g_ncleans; i++) if (g_cleans[i].addr == a) return &g_cleans[i];
    return NULL;
}
static void entry_jump(uint32_t addr, uint32_t to) {
    uint8_t *p = (uint8_t *)(uintptr_t)addr; uint32_t rel = to - (addr + 5);
    p[0] = 0xe9; memcpy(p + 1, &rel, 4);
}
static void clean_apply(void) {
#ifdef __i386__
    int n = 0;
    for (int i = 0; i < g_ncleans; i++)
        if (!hook_fn(g_cleans[i].addr)) { entry_jump(g_cleans[i].addr, clean_stub(g_cleans[i].addr, g_cleans[i].ecx_free, g_cleans[i].depth, 0)); n++; }
    if (g_ncleans) ylog("clean stack: %d original functions, %d C versions", n, g_ncleans - n);
#endif
}

static int hook_cmp(const void *a, const void *b) { uint32_t x = (*(const struct ygo_hook **)a)->addr, y = (*(const struct ygo_hook **)b)->addr; return x < y ? -1 : x > y; }
void hooks_apply(void) {
    const char *spec = getenv("YGO_HOOKS");
    int total = __stop_ygo_hooks - __start_ygo_hooks, n = 0;
    clean_load();
    check_init();
    if (g_checking && !g_ncleans) yfatal("YGO_CHECK needs YGO_CLEAN_STACK");
    if (spec && !strcmp(spec, "none")) { ylog("decomp: %d functions available, hooks disabled", total); clean_apply(); return; }
    /* the C versions' callees run at the original's stack depth (see x86_frame_depth), so stack addresses and
     * leftover stack bytes they see match. YGO_HOOK_FRAMES=0 turns that off */
    int frames = getenv("YGO_HOOK_FRAMES") ? atoi(getenv("YGO_HOOK_FRAMES")) : 1;   /* 0 turns it off, 2 also logs each depth */
    /* in address order, so hook thunk numbers don't depend on how the linker laid out the section */
    const struct ygo_hook **order = (malloc)(total * sizeof *order);
    for (int i = 0; i < total; i++) order[i] = &__start_ygo_hooks[i];
    qsort(order, total, sizeof *order, hook_cmp);
    for (int i = 0; i < total; i++) {
        const struct ygo_hook *h = order[i];
        if (spec && !strncmp(spec, "only:", 5) && !listed(spec + 5, h->addr)) continue;
        if (spec && !strncmp(spec, "skip:", 5) && listed(spec + 5, h->addr)) continue;
        if (rival_patches(h->addr)) continue;
        if (i + 1 < total && order[i + 1]->addr - h->addr < 5) continue;   /* no room for the jump */
        uint32_t depth = frames ? x86_frame_depth(h->addr) : 0;
        if (frames > 1) ylog("frame %08x %x", h->addr, depth);
        uint32_t to = hook_stub(h->fn, h->name, depth);
#ifdef __i386__
        struct clean *c = clean_find(h->addr);
        if (g_checking && !c) continue;
        if (c) to = clean_stub(h->addr, c->ecx_free, c->depth, to);
        if (g_checking) to = check_stub(h, clean_stub(h->addr, c->ecx_free, c->depth, 0), to);
#endif
        entry_jump(h->addr, to);
        g_hook_on[h - __start_ygo_hooks] = 1;
        n++;
    }
    (free)(order);
    clean_apply();
    ylog("decomp: %d of %d decompiled functions installed", n, total);
}

/* ---- coverage: YGO_COVERAGE=<file of hex addresses, first column> YGO_COVERAGE_OUT=<file> ---- */
static uint32_t *g_cov_addr; static uint8_t *g_cov_orig, *g_cov_hit; static uint32_t g_cov_mask;
static const char *g_cov_out;
static uint32_t cov_slot(uint32_t a) {
    uint32_t i = (a * 2654435761u) & g_cov_mask;
    while (g_cov_addr[i] && g_cov_addr[i] != a) i = (i + 1) & g_cov_mask;
    return i;
}
#ifdef __i386__
static void cov_trap(int sig, siginfo_t *si, void *uc_) {
    ucontext_t *uc = uc_;
    uint32_t a = uc->uc_mcontext.gregs[REG_EIP] - 1, i = cov_slot(a);
    if (g_cov_addr[i] != a) { fprintf(stderr, "stray int3 at %08x\n", a); det_trace_flush(); host_exit(72); }
    *(uint8_t *)(uintptr_t)a = g_cov_orig[i];
    g_cov_hit[i] = 1;
    uc->uc_mcontext.gregs[REG_EIP] = a;
}
#endif
void coverage_init(void) {
    const char *in = getenv("YGO_COVERAGE");
    if (!in) return;
#ifndef __i386__
    yfatal("coverage tracing needs the native build");
#else
    g_cov_out = getenv("YGO_COVERAGE_OUT"); if (!g_cov_out) g_cov_out = "coverage.txt";
    FILE *f = fopen(in, "r"); if (!f) yfatal("cannot read %s", in);
    uint32_t cap = 1 << 20; g_cov_mask = cap - 1;
    g_cov_addr = calloc(cap, 4); g_cov_orig = calloc(cap, 1); g_cov_hit = calloc(cap, 1);
    char line[256]; int n = 0;
    while (fgets(line, sizeof line, f)) {
        char *end; uint32_t a = strtoul(line, &end, 16);
        if (end == line || a < 0x401000 || a >= 0x401000 + 0x1d9000) continue;
        uint32_t i = cov_slot(a); if (g_cov_addr[i]) continue;
        g_cov_addr[i] = a; g_cov_orig[i] = *(uint8_t *)(uintptr_t)a; *(uint8_t *)(uintptr_t)a = 0xcc; n++;
        if ((uint32_t)n > cap / 2) yfatal("too many coverage addresses");
    }
    fclose(f);
    struct sigaction sa = {0}; sa.sa_sigaction = cov_trap; sa.sa_flags = SA_SIGINFO | SA_ONSTACK | SA_NODEFER;
    sigaction(SIGTRAP, &sa, NULL);
    ylog("coverage: tracing %d addresses", n);
#endif
}
/* ---- YGO_SAMPLE=<file>: where host CPU time goes (native), as host eip and count per line ---- */
#ifdef __i386__
static uint32_t *g_smp, *g_smp_eip; static const char *g_smp_out;
#define SMP_BUCKETS (1u << 22)
static void smp_tick(int sig, siginfo_t *si, void *uc_) {
    uint32_t eip = ((ucontext_t *)uc_)->uc_mcontext.gregs[REG_EIP];
    uint32_t i = (eip >> 2) & (SMP_BUCKETS - 1);   /* buckets can collide; the last eip seen names it */
    __atomic_fetch_add(&g_smp[i], 1, __ATOMIC_RELAXED);
    g_smp_eip[i] = eip;
}
#endif
void sample_init(void) {
#ifdef __i386__
    if (!(g_smp_out = getenv("YGO_SAMPLE"))) return;
    g_smp = calloc(SMP_BUCKETS, 4); g_smp_eip = calloc(SMP_BUCKETS, 4);
    struct sigaction sa = {0}; sa.sa_sigaction = smp_tick; sa.sa_flags = SA_SIGINFO | SA_RESTART | SA_ONSTACK;
    sigaction(SIGPROF, &sa, NULL);
    struct itimerval it = { { 0, 1000 }, { 0, 1000 } };
    setitimer(ITIMER_PROF, &it, NULL);
#endif
}
static void sample_dump(void) {
#ifdef __i386__
    if (!g_smp || !g_smp_out) return;
    FILE *f = fopen(g_smp_out, "w"); g_smp_out = NULL; if (!f) return;
    for (uint32_t i = 0; i < SMP_BUCKETS; i++) if (g_smp[i]) fprintf(f, "%08x %u\n", g_smp_eip[i], g_smp[i]);
    fclose(f);
#endif
}
void coverage_dump(void) {
    sample_dump();
    if (!g_cov_addr || !g_cov_out) return;
    FILE *f = fopen(g_cov_out, "w"); if (!f) return;
    for (uint32_t i = 0; i <= g_cov_mask; i++) if (g_cov_addr[i] && g_cov_hit[i]) fprintf(f, "%08x\n", g_cov_addr[i]);
    fclose(f);
    g_cov_out = NULL;
}
