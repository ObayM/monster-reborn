/* Every host function the game can reach (imports, GetProcAddress results, COM methods) gets a
 * 16-byte thunk at a fixed guest address, handed out in first-use order. Guest-visible function
 * pointers then don't depend on the build, and the interpreter can tell a host call by address.
 *
 * Natively a thunk moves the call onto the thread's host stack, so the game's stack only ever
 * holds what the game wrote. The game reads uninitialized stack now and then, and this keeps
 * that garbage the same across builds and under the interpreter. */
#define _GNU_SOURCE
#include "win.h"
#include <pthread.h>
#include <sys/mman.h>

struct thunk g_thunks[THUNK_MAX];
int g_nthunks;
static pthread_mutex_t g_tlock = PTHREAD_MUTEX_INITIALIZER;
static uint8_t *g_tmem;
#define TRAP_IDX THUNK_TRAP_IDX
#define TRAP_ADDR (THUNK_BASE + TRAP_IDX * THUNK_SIZE)

/* ---- signatures ---- */
extern const struct host_sig __start_host_sigs[], __stop_host_sigs[];
static const char *skip_ws(const char *p) { while (*p == ' ' || *p == '\t' || *p == '\n') p++; return p; }
static int has_word(const char *s, const char *e, const char *w) {
    size_t n = strlen(w);
    for (const char *p = s; p + n <= e; p++)
        if (!memcmp(p, w, n) && (p == s || !(p[-1] == '_' || (p[-1] | 32) >= 'a' && (p[-1] | 32) <= 'z')) &&
            !(p[n] == '_' || (p[n] | 32) >= 'a' && (p[n] | 32) <= 'z' || p[n] >= '0' && p[n] <= '9')) return 1;
    return 0;
}
/* 0 for a full word, else its bytes, + 4 if signed */
static int arg_width(const char *s, const char *e) {
    static const struct { const char *name; int width; } types[] = {
        {"uint8_t", 1}, {"BYTE", 1}, {"int8_t", 5}, {"char", 5}, {"uint16_t", 2}, {"WORD", 2}, {"WCHAR", 2}, {"ATOM", 2}, {"int16_t", 6}, {"short", 6} };
    if (memchr(s, '*', e - s) || memchr(s, '[', e - s)) return 0;
    for (size_t i = 0; i < sizeof types / sizeof *types; i++)
        if (has_word(s, e, types[i].name)) return has_word(s, e, "unsigned") ? types[i].width & 3 : types[i].width;
    return 0;
}
/* number of 32-bit argument words, or -1 if some argument isn't one word, -2 for varargs */
static int sig_parse(const char *ret, const char *args, uint8_t *isvoid, uint64_t *narrow) {
    const char *r = skip_ws(ret), *re = r + strlen(r);
    *isvoid = !strcmp(r, "void") ? 1 : has_word(r, re, "uint64_t") ? RET64 : 0;
    if (has_word(r, re, "double") || has_word(r, re, "float") || has_word(r, re, "int64_t")) return -1;
    const char *p = skip_ws(args);
    if (*p == '(') p++;
    const char *end = args + strlen(args);
    while (end > p && end[-1] != ')') end--;
    if (end > p) end--;
    const char *q = skip_ws(p);
    if (q == end || (!strncmp(q, "void", 4) && skip_ws(q + 4) == end)) return 0;
    int n = 0, depth = 0;
    for (const char *s = q, *c = q; c <= end; c++) {
        if (c < end && *c == '(') depth++;
        else if (c < end && *c == ')') depth--;
        else if (c == end || (*c == ',' && !depth)) {
            if (strstr(s, "...") && strstr(s, "...") < c) return -2;
            int ptr = memchr(s, '*', c - s) != NULL;
            if (!ptr && (has_word(s, c, "double") || has_word(s, c, "float") || has_word(s, c, "int64_t") || has_word(s, c, "uint64_t") ||
                         has_word(s, c, "struct") || has_word(s, c, "RECT") || has_word(s, c, "POINT") || has_word(s, c, "SIZE") ||
                         has_word(s, c, "GUID") || has_word(s, c, "MSG"))) return -1;
            if (n < 16) *narrow |= (uint64_t)arg_width(s, c) << 4 * n;
            n++; s = c + 1;
        }
    }
    return n;
}
static void sig_fill(struct thunk *t) {
    t->nargs = -1;
    for (const struct host_sig *s = __start_host_sigs; s < __stop_host_sigs; s++)
        if (s->fn == t->fn) { t->nargs = sig_parse(s->ret, s->args, &t->isvoid, &t->narrow); t->conv = s->conv; return; }
}

void thunk_sig(void *fn, int *nargs, int *isvoid, int *conv) {
    struct thunk t = { .fn = fn }; sig_fill(&t);
    *nargs = t.nargs; *isvoid = t.isvoid; *conv = t.conv;
}

uint32_t thunk_retmask(const void *fn) {   /* the bits of eax that mean something */
    for (const struct host_sig *s = __start_host_sigs; s < __stop_host_sigs; s++) if (s->fn == fn) {
        const char *r = s->ret, *e = r + strlen(r); if (strchr(r, '*')) return ~0u;
        return has_word(r, e, "uint8_t") || has_word(r, e, "int8_t") ? 0xff : has_word(r, e, "uint16_t") || has_word(r, e, "int16_t") ? 0xffff : ~0u;
    }
    return ~0u;
}

/* ---- native trampolines ---- */
#ifdef __i386__
/* game -> host: eax = host fn. Copies 32 argument words to the host stack, calls, then returns to
 * the game with esp past whatever the callee popped. ecx/edx pass through for thiscall/fastcall,
 * and come back as 0 (the interpreter does the same) so no host value reaches game memory. A hook
 * that returns uint64_t keeps edx. */
#define HOST_TRAMP(name, set_guest_sp, clear_edx) ".text\n.globl " name "\n" name ":\n" \
        "mov %eax, %fs:0x1ff8\n" \
        "mov %fs:0x1ff0, %eax\n" \
        "mov %esp, -4(%eax)\n" \
        "mov %esi, -8(%eax)\n" \
        "mov %edi, -12(%eax)\n" \
        "mov %ecx, -16(%eax)\n" \
        "mov %fs:0x1ff4, %esi\n" \
        "mov %esi, -20(%eax)\n" \
        set_guest_sp \
        "mov (%esp), %esi\n" \
        "mov %esi, -24(%eax)\n" \
        "lea 4(%esp), %esi\n" \
        "lea -152(%eax), %edi\n" \
        "mov %edi, %esp\n" \
        "mov $32, %ecx\n" \
        "cld\n rep movsl\n" \
        "mov -16(%eax), %ecx\n" \
        "call *%fs:0x1ff8\n" \
        "mov %fs:0x1ff0, %ecx\n" \
        "mov %esp, %esi\n" \
        "sub %ecx, %esi\n" \
        "add $152, %esi\n" \
        "mov -20(%ecx), %edi\n" \
        "mov %edi, %fs:0x1ff4\n" \
        "mov -4(%ecx), %edi\n" \
        "lea 4(%edi,%esi), %esp\n" \
        "mov -24(%ecx), %edi\n" \
        "mov %edi, %fs:0x1ffc\n" \
        "mov -8(%ecx), %esi\n" \
        "mov -12(%ecx), %edi\n" \
        "xor %ecx, %ecx\n" \
        clear_edx \
        "jmp *%fs:0x1ffc\n"
__asm__(HOST_TRAMP("host_tramp", "mov %esp, %fs:0x1ff4\n", "xor %edx, %edx\n"));
/* hooks: callees of the C version run as deep below the entry esp as the original's did (TEB hook_depth) */
#define HOOK_GUEST_SP "mov %esp, %esi\n sub %fs:0x1fec, %esi\n mov %esi, %fs:0x1ff4\n"
__asm__(HOST_TRAMP("host_tramp_hook", HOOK_GUEST_SP, "xor %edx, %edx\n"));
__asm__(HOST_TRAMP("host_tramp_hook64", HOOK_GUEST_SP, ""));
/* host -> game: native_guest_call(fn, ecx, edx, n, args) pushes the args and TRAP_ADDR on the game
 * stack at guest_sp and jumps to fn; the trap thunk lands in guest_ret, which returns from here. */
uint64_t native_guest_call(uint32_t fn, uint32_t ecx, uint32_t edx, int n, const uint32_t *args);
__asm__(".text\n.globl native_guest_call\nnative_guest_call:\n"
        "push %ebp\n mov %esp, %ebp\n push %ebx\n push %esi\n push %edi\n"
        "pushl %fs:0x1ff0\n pushl %fs:0x1ff4\n"
        "mov %esp, %fs:0x1ff0\n"
        "mov 20(%ebp), %ecx\n"
        "mov %fs:0x1ff4, %edi\n"
        "lea 4(,%ecx,4), %eax\n"
        "sub %eax, %edi\n"
        "mov %edi, %ebx\n"
        "movl $0xb0fff0, (%edi)\n"
        "add $4, %edi\n"
        "mov 24(%ebp), %esi\n"
        "cld\n rep movsl\n"
        "mov 8(%ebp), %eax\n"
        "mov 12(%ebp), %ecx\n"
        "mov 16(%ebp), %edx\n"
        "mov %ebx, %esp\n"
        "xor %ebx, %ebx\n xor %esi, %esi\n xor %edi, %edi\n xor %ebp, %ebp\n"
        "jmp *%eax\n"
        ".globl guest_ret\nguest_ret:\n"
        "mov %esp, %ecx\n"
        "mov %fs:0x1ff0, %esp\n"
        "cmpl $0, %fs:0x1fe8\n je 2f\n"                         /* after a catch inside fn, skip the host frames the throw went through */
        "cmp %ecx, %fs:0x1fe8\n jae 2f\n"
        "1: cmp %ecx, (%esp)\n jae 2f\n"
        "mov 4(%esp), %esp\n jmp 1b\n"
        "2: popl %fs:0x1ff4\n popl %fs:0x1ff0\n"
        "pop %edi\n pop %esi\n pop %ebx\n pop %ebp\n ret\n");
void host_tramp(void), host_tramp_hook(void), host_tramp_hook64(void), guest_ret(void);
_Static_assert(TRAP_ADDR == 0xb0fff0, "trap address is hardcoded in native_guest_call");
#endif

static _Noreturn void CDECL thunk_unimpl(uint32_t idx) {
    yfatal("unimplemented API called: %s", g_thunks[idx].name);
}

static void map_thunks(void) {
    if (g_tmem) return;
#ifdef __EMSCRIPTEN__
    g_tmem = (uint8_t *)THUNK_BASE;
#else
    g_tmem = mmap((void *)THUNK_BASE, THUNK_MAX * THUNK_SIZE, PROT_READ | PROT_WRITE | PROT_EXEC,
                  MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
#endif
    if (g_tmem != (void *)THUNK_BASE) yfatal("cannot map thunks at %08x", THUNK_BASE);
    memset(g_tmem, 0xcc, THUNK_MAX * THUNK_SIZE);
    uint8_t *p = g_tmem + TRAP_IDX * THUNK_SIZE;
    if (g_interp) { interp_patch_thunk(p, 0xffffffff); return; }
#ifdef __i386__
    p[0] = 0xe9; uint32_t rel = (uint32_t)guest_ret - (uint32_t)(p + 5); memcpy(p + 1, &rel, 4);
#endif
}
void thunks_init(void) { pthread_mutex_lock(&g_tlock); map_thunks(); pthread_mutex_unlock(&g_tlock); }

/* decomp hooks get their own range, so API thunk addresses don't depend on which hooks are on */
#define HOOK_IDX0 (TRAP_IDX + 1)
static int g_nhooks;
/* hooks take two slots, room for setting hook_depth */
static uint32_t thunk_new_locked(void *fn, const char *name, int hook, uint32_t depth) {
    map_thunks();
    if (hook ? HOOK_IDX0 + 2 * g_nhooks + 2 > THUNK_MAX : g_nthunks == TRAP_IDX) yfatal("out of thunks");
    int i = hook ? HOOK_IDX0 + 2 * g_nhooks++ : g_nthunks++;
    struct thunk *t = &g_thunks[i];
    t->fn = fn; t->name = name; t->depth = depth;
    if (fn) sig_fill(t);
    uint8_t *p = g_tmem + i * THUNK_SIZE;
    if (g_interp) { interp_patch_thunk(p, i); return THUNK_BASE + i * THUNK_SIZE; }
#ifdef __i386__
    if (fn && (depth || t->isvoid == RET64)) {
        p[0] = 0xb8; memcpy(p + 1, &fn, 4);                        /* mov eax, fn; mov fs:[0x1fec], depth; jmp host_tramp_hook */
        static const uint8_t mov_fs[7] = { 0x64, 0xc7, 0x05, 0xec, 0x1f, 0x00, 0x00 };
        memcpy(p + 5, mov_fs, 7); memcpy(p + 12, &depth, 4);
        p[16] = 0xe9; uint32_t rel = (uint32_t)(t->isvoid == RET64 ? host_tramp_hook64 : host_tramp_hook) - (uint32_t)(p + 21); memcpy(p + 17, &rel, 4);
    } else if (fn) {
        p[0] = 0xb8; memcpy(p + 1, &fn, 4);                        /* mov eax, fn; jmp host_tramp */
        p[5] = 0xe9; uint32_t rel = (uint32_t)host_tramp - (uint32_t)(p + 10); memcpy(p + 6, &rel, 4);
    } else {
        p[0] = 0x68; memcpy(p + 1, &i, 4);                         /* push i; call thunk_unimpl */
        p[5] = 0xe8; uint32_t rel = (uint32_t)thunk_unimpl - (uint32_t)(p + 10); memcpy(p + 6, &rel, 4);
    }
#endif
    return THUNK_BASE + i * THUNK_SIZE;
}

uint32_t thunk_of(void *fn, const char *name) {
    pthread_mutex_lock(&g_tlock);
    uint32_t a = 0;
    for (int i = 0; i < g_nthunks && !a; i++) if (fn && g_thunks[i].fn == fn) a = THUNK_BASE + i * THUNK_SIZE;
    if (!a) a = thunk_new_locked(fn, name, 0, 0);
    pthread_mutex_unlock(&g_tlock);
    return a;
}

/* a hook stub: the original entry jumps here, this moves the call to the host stack like a thunk */
uint32_t hook_stub(void *fn, const char *name, uint32_t depth) {
    pthread_mutex_lock(&g_tlock);
    uint32_t a = thunk_new_locked(fn, name, 1, depth);
    pthread_mutex_unlock(&g_tlock);
    return a;
}

/* COM vtables live in the guest heap and hold thunk addresses */
void **guest_vtbl(void **host, int n) {
    static struct { void **host, **guest; } cache[32]; static int ncache;
    pthread_mutex_lock(&g_tlock);
    for (int i = 0; i < ncache; i++) if (cache[i].host == host) { pthread_mutex_unlock(&g_tlock); return cache[i].guest; }
    pthread_mutex_unlock(&g_tlock);
    uint32_t *g = ymalloc(n * 4);
    for (int i = 0; i < n; i++) g[i] = check_wrap(thunk_of(host[i], NULL));
    pthread_mutex_lock(&g_tlock);
    if (ncache == 32) yfatal("too many vtables");
    cache[ncache].host = host; cache[ncache].guest = (void **)g; ncache++;
    pthread_mutex_unlock(&g_tlock);
    return (void **)g;
}

/* ---- host -> game ---- */
uint64_t guest_call64(uint32_t fn, int conv, int n, const uint32_t *args) {
    if (g_interp) return interp_call(fn, conv, n, args);
#ifndef __i386__
    yfatal("native game code needs the x86 build");
#else
    int nreg = conv == CONV_THIS ? 1 : conv == CONV_FAST ? 2 : 0;
    if (nreg > n) nreg = n;
    uint32_t ecx = nreg > 0 ? args[0] : 0, edx = nreg > 1 ? args[1] : 0;
    if (g_checking) check_call(fn, conv == CONV_CDECL ? 0 : n - nreg);
    return native_guest_call(fn, ecx, edx, n - nreg, args + nreg);
#endif
}
uint32_t guest_call(uint32_t fn, int conv, int n, const uint32_t *args) { return (uint32_t)guest_call64(fn, conv, n, args); }
void guest_shift(int by) { if (g_interp) interp_shift(by); else cur_teb()->guest_sp += by; }
uint32_t guest_frame(void) { return g_interp ? interp_esp() : cur_teb()->guest_sp; }
uint32_t guest_args(void) { return g_interp ? interp_args() : *(uint32_t *)(uintptr_t)(cur_teb()->host_sp - 4) + 4; }
uint32_t guest_start(uint32_t fn, uint32_t arg, uint32_t stack_top) {
    cur_teb()->guest_sp = stack_top;
    return guest_call(fn, CONV_STD, 1, &arg);
}
