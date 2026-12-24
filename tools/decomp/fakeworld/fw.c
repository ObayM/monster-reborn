/* fw.c: the fake world. Runs the original and the C version of a function in the interpreter, in made-up memory and with
 * every call faked, compares what they did, and changes the made-up values until every branch has gone both ways.
 * fw [-t SECONDS] [-n RUNS] [-v] IMAGE BLOCKS SIGS FILE.o.. ; fw -r "SEED GARB key:size=val .." for one run, told in full */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>
#include <setjmp.h>
#include <math.h>
#include <time.h>
#include <elf.h>
#include <unistd.h>
#include <sys/wait.h>
typedef uint32_t u32; typedef uint64_t u64; typedef uint8_t u8;
static jmp_buf g_jb; enum { E_OK, E_TRAP, E_LONG, E_DIFF, E_SKIP, E_THREW };
static char g_why[200];
static _Noreturn void stop(int how, const char *f, ...) { va_list v; va_start(v, f); vsnprintf(g_why, sizeof g_why, f, v); va_end(v); longjmp(g_jb, how); }
#define yfatal(...) stop(E_TRAP, __VA_ARGS__)
static uint32_t now_ms(void) { return 0; }
#define IMG 0x401000u
#define DATA 0x5eb000u
#define IMGEND 0xa62000u
#define TEXT 0x1d9000u
#define OBJ 0x70000000u
#define SO 0x0b000000u   /* the original's stack, also what the C version's calls would use */
#define SC 0x0c000000u   /* the C version's own */
#define SSZ 0x100000u
#define FS 0x0d000000u
#define EXT 0x7f000000u
#define SENT 0x7e5713abu
#define OBJMAX (1 << 22)
static u8 *img, *obj, *obj0, objw[OBJMAX >> 5]; static int objd; static u32 objsz;
static u32 g_seed, g_garb; static int g_mode;   /* what values are like in this run */
static u32 mix(u64 x) { x ^= x >> 31; x *= 0x9e3779b97f4a7c15ull; x ^= x >> 29; x *= 0xbf58476d1ce4e5b9ull; x ^= x >> 32; return (u32)x; }
static u32 junk(u64 k) { return g_garb == 0 ? 0 : g_garb == ~0u ? ~0u : mix(k + g_garb * 0x10001ull) | 0x01010101; }
static u32 rx = 1; static u32 rnd(void) { rx ^= rx << 13; rx ^= rx >> 17; rx ^= rx << 5; return rx; }
static u32 K[4096]; static int nK;   /* numbers in the function */
#define KEY(kind, k, x) ((u64)((u32)(kind) << 24 | (k)) << 32 | (u32)(x))
enum { M_HEAP, M_RET, M_ARG, M_OUT, M_CHG };
struct ov { u64 key; u32 v; u8 size; };
struct in { u32 seed; int n; struct ov o[48]; };
static struct in g_in;
static u32 pick(u64 key) {
    u32 h = mix(key * 31 + g_seed * 0x1234567ull), r = h & 255, x = h >> 8, p = g_mode == 0 ? 90 : g_mode == 1 ? 40 : g_mode == 2 ? 170 : 110;
    if (r < p) return 0x10000000 + (mix(h) % 0x5f000) * 0x1000;
    r = (r - p) * 255 / (255 - p);
    if (r < 60) return x & 7; if (r < 95) return 0; if (r < 110) return ~0u; if (r < 130) return x & 255; if (r < 175 && nK) return K[x % nK] + (x >> 16) % 3 - 1; if (r < 190) return x & 0xffff; if (r < 200) return (x & 0xff) << 16; if (r < 215) return 0x80000000 | x; if (r < 235) { float f = (int)(x & 0x3ff) - 200; u32 b; memcpy(&b, &f, 4); return b; }
    return mix(x);
}
static u32 word_of(u64 key) {
    u32 a = (u32)key, v = !(key >> 32) && a >= DATA && a < IMGEND && *(u32 *)(img + (a - IMG)) && (mix(key + g_seed) & 1) ? *(u32 *)(img + (a - IMG)) : pick(key);
    for (int i = 0; i < g_in.n; i++) { const struct ov *o = &g_in.o[i]; if ((o->key & ~3ull) != key) continue; u32 m = o->size >= 4 ? ~0u : (1u << 8 * o->size) - 1, s = (o->key & 3) * 8; v = (v & ~(m << s)) | (o->v & m) << s; }
    if (v - SO < 0x3000000u) v ^= 0x20000000;   /* nobody hands out stack addresses */
    return v;
}
/* what was read before it was written */
static struct rl { u64 key; u32 v; u8 size; } L[1024]; static int nL;
static void note(u64 key, u32 v, int size) { if (nL < 1024) L[nL++] = (struct rl){ key, v, size }; }
#define HN (1 << 15)
struct cell { u32 a, gen, v, init, ck; u8 wr, lg, cm; };   /* ck, cm: the call that last changed it (+ 1), and which bytes */
static struct cell H2[2][HN]; static u32 lst[2][HN]; static int nl[2]; static u32 gen; static int who;   /* 0 the original, 1 the C version */
static u32 sv[2][2][SSZ / 4], ss[2][2][SSZ / 4];   /* [who][which stack]: words, and gen << 4 | which bytes are set */
static int g_writes; static u32 hs;   /* changes with what's in memory */
static u32 g_trap;
/* every heap word a run wrote, for the slow comparison */
#define NR 7
static struct { u32 a, v, k; } WL[NR][40000]; static int nWL[NR], g_log = -1; static int nC, iC;
static struct cell *find(u32 a) {
    if (a < 0x10000 || a >> 31) { g_trap = a; yfatal("no memory at %x", a); }
   
    struct cell *T = H2[who]; u32 h = (a * 2654435761u) >> 17;
    for (;; h = (h + 1) & (HN - 1)) {
        struct cell *c = &T[h];
        if (c->gen != gen) { if (nl[who] > HN / 2) stop(E_LONG, "too much memory"); c->a = a; c->gen = gen; c->wr = c->lg = c->cm = c->ck = 0; c->v = c->init = word_of(a); lst[who][nl[who]++] = h; return c; }
        if (c->a == a) return c;
    }
}
static int on_stack(u32 a) { return a - SO < SSZ || a - SC < SSZ; }
static u32 norm(u32 v) { return on_stack(v) ? 0x57ac57ac : v; }
static u32 smask(u32 a) { int w = a - SC < SSZ; u32 i = (a & (SSZ - 1)) >> 2, s = ss[who][w][i]; return s >> 4 == gen ? s & 15 : 0; }
static u32 *sword(u32 a, u32 **st) { int w = a - SC < SSZ; u32 i = (a & (SSZ - 1)) >> 2; u32 *v = &sv[who][w][i]; *st = &ss[who][w][i]; if (**st >> 4 != gen) { **st = gen << 4; *v = junk(a); } return v; }
static u32 rd_word(u32 a, int size, u32 full) {
    if (on_stack(a)) { u32 *st; return *sword(a, &st); }
    if (a >= IMG && a < DATA) return *(u32 *)(img + (a - IMG));
    if (a - OBJ < objsz) return *(u32 *)(obj + (a - OBJ));
    if (a - FS < 0x1000) return ~0u;
    struct cell *c = find(a); u32 off = full & 3, lane = size == 4 ? 64 : size == 2 ? 16 << (off >> 1) : 1 << off, by = size == 4 ? 15 : ((1 << size) - 1) << off;
    if (!(c->wr & by) && !(c->lg & lane)) { c->lg |= lane; if (!(by & c->cm) || !(by & ~c->cm)) note(by & c->cm ? KEY(M_CHG, c->ck - 1, full) : full, size == 4 ? c->v : (c->v >> 8 * off) & (size == 2 ? 0xffff : 0xff), size); }
    return c->v;
}
static void wr_word(u32 a, u32 v, u32 m, int by) {
    if (on_stack(a)) { u32 *st, *p = sword(a, &st); *p = (*p & ~m) | (v & m); *st |= by; return; }
    if (a >= IMG && a < DATA) yfatal("writes to %x", a);
    if (a - OBJ < objsz) { if (!who || !objw[(a - OBJ) >> 5]) yfatal("writes to %x", a); u32 *p = (u32 *)(obj + (a - OBJ)); *p = (*p & ~m) | (v & m); objd = 1; return; }
    if (a - FS < 0x1000) return;
    struct cell *c = find(a); u32 n = (c->v & ~m) | (v & m); if (g_writes) printf("      %c writes %x: %x -> %x\n", "oc"[who], a, c->v, n); hs ^= mix((u64)a << 32 | norm(c->v)) ^ mix((u64)a << 32 | norm(n)); c->v = n; c->wr |= by; if (g_log >= 0) { if (nWL[g_log] == 40000) stop(E_LONG, "writes too much"); WL[g_log][nWL[g_log]].a = a; WL[g_log][nWL[g_log]].v = n; WL[g_log][nWL[g_log]++].k = who ? nC : iC; }
}
static u32 rdn(u32 a, int n) {
    u32 o = a & 3; if (o + n <= 4) { u32 v = rd_word(a & ~3u, n, a) >> 8 * o; return n == 4 ? v : v & ((1u << 8 * n) - 1); }
    u32 v = 0; for (int i = 0; i < n; i++) v |= ((rd_word((a + i) & ~3u, 1, a + i) >> 8 * ((a + i) & 3)) & 255) << 8 * i; return v;
}
static void wrn(u32 a, u32 v, int n) {
    u32 o = a & 3; if (o && n == 4 && on_stack(v) && !on_stack(a)) yfatal("stack address to %x", a); if (o + n <= 4) { u32 m = n == 4 ? ~0u : (1u << 8 * n) - 1; wr_word(a & ~3u, v << 8 * o, m << 8 * o, (1 << n) - 1 << o); return; }
    for (int i = 0; i < n; i++) wr_word((a + i) & ~3u, (v >> 8 * i & 255) << 8 * ((a + i) & 3), 255u << 8 * ((a + i) & 3), 1 << ((a + i) & 3));
}
#define HOT static inline __attribute__((always_inline))
static uint8_t rd8(u32 a) { return rdn(a, 1); }
static uint16_t rd16(u32 a) { return rdn(a, 2); }
static u32 rd32(u32 a) { return rdn(a, 4); }
static u64 rd64(u32 a) { u32 l = rdn(a, 4); return (u64)rdn(a + 4, 4) << 32 | l; }
static void wr8(u32 a, uint8_t v) { wrn(a, v, 1); }
static void wr16(u32 a, uint16_t v) { wrn(a, v, 2); }
static void wr32(u32 a, u32 v) { wrn(a, v, 4); }
static void wr64(u32 a, u64 v) { wrn(a, (u32)v, 4); wrn(a + 4, v >> 32, 4); }
static u32 rdsz(u32 a, int sz) { return rdn(a, sz); }
static void wrsz(u32 a, u32 v, int sz) { wrn(a, v, sz); }
#define PTR(a) (obj)
static void aot_unused(void) {}
#define aot_find(a) (-1)
#include "fx.h"
static struct cpu *t_cpu; static struct cpu g_cpu;
static _Noreturn void bad_at(uint32_t eip, const char *what) { stop(E_TRAP, "%s at %x", what, eip); }
static _Noreturn void bad(struct cpu *c, const char *what) { bad_at(c->ieip, what); }
static void host_dispatch(struct cpu *c, u32 i) { bad(c, "host"); }
static void run(struct cpu *c) {}
#include "fx.c"

/* what calls of each function look like */
struct sig { u32 fn; int conv, n, ret; u8 w[24]; }; static struct sig *S; static int nS;
static int parse(const char *t) { return strstr(t, "64") || strstr(t, "double") && !strchr(t, '*') ? 8 : strchr(t, '*') || strstr(t, "32") ? 4 : strstr(t, "16") || strstr(t, "short") || strstr(t, "WCHAR") ? 2 : strstr(t, "8_t") || strstr(t, "char") || strstr(t, "bool") || strstr(t, "BYTE") ? 1 : 4; }
static void parse_args(char *a, struct sig *s) {
    s->n = 0; while (*a == '(' || *a == ' ') a++; char *e = a + strlen(a); while (e > a && (e[-1] == ')' || e[-1] == ' ')) *--e = 0;
    if (!*a || !strcmp(a, "void")) return;
    for (char *p = strtok(a, ","); p && s->n < 24; p = strtok(NULL, ",")) { int w = parse(p); s->w[s->n++] = w == 8 ? 4 : w; if (w == 8) s->w[s->n++] = 4; }
}
static struct sig *sig_of(u32 fn) { int l = 0, h = nS; while (l < h) { int m = (l + h) / 2; if (S[m].fn < fn) l = m + 1; else h = m; } return l < nS && S[l].fn == fn ? &S[l] : NULL; }

/* the C version's file */
struct hook { u32 addr, fn; struct sig s; char name[80], ret[24]; } hk[64]; static int nhk;
static struct { u32 a; char name[48]; } ex[256]; static int nex;
static u32 ext(const char *n) { for (int i = 0; i < nex; i++) if (!strcmp(ex[i].name, n)) return ex[i].a; snprintf(ex[nex].name, 48, "%s", n); ex[nex].a = EXT + 16 * nex; return ex[nex++].a; }
static u8 *slurp(const char *f, long *n) { FILE *h = fopen(f, "rb"); if (!h) { perror(f); exit(2); } fseek(h, 0, 2); *n = ftell(h); rewind(h); u8 *p = calloc(1, *n + 16); if (fread(p, 1, *n, h) != *n) exit(2); fclose(h); return p; }
static int load(const char *file) {
    long n; u8 *f = slurp(file, &n); Elf32_Ehdr *e = (void *)f; Elf32_Shdr *s = (void *)(f + e->e_shoff); const char *sn = (char *)f + s[e->e_shstrndx].sh_offset; static u32 at[4096];
    nex = nhk = 0; objsz = 0; memset(obj, 0, OBJMAX); memset(objw, 0, sizeof objw); int sym = 0;
    for (int i = 0; i < e->e_shnum; i++) { at[i] = 0; if (s[i].sh_type == SHT_SYMTAB) sym = i; if (!(s[i].sh_flags & SHF_ALLOC)) continue; objsz = (objsz + 31) & ~31u; at[i] = OBJ + objsz; if (s[i].sh_type != SHT_NOBITS) memcpy(obj + objsz, f + s[i].sh_offset, s[i].sh_size); if (s[i].sh_flags & SHF_WRITE) memset(objw + (objsz >> 5), 1, (s[i].sh_size + 31) >> 5); objsz += s[i].sh_size; if (objsz > OBJMAX - 65536) { puts("file too big"); return 0; } }
    Elf32_Sym *y = (void *)(f + s[sym].sh_offset); const char *yn = (char *)f + s[s[sym].sh_link].sh_offset;
    for (int i = 0; i < e->e_shnum; i++) {
        if (s[i].sh_type != SHT_REL || !at[s[i].sh_info]) continue;
        Elf32_Rel *r = (void *)(f + s[i].sh_offset);
        for (u32 k = 0; k < s[i].sh_size / sizeof *r; k++) {
            Elf32_Sym *q = &y[ELF32_R_SYM(r[k].r_info)]; u32 v, p = at[s[i].sh_info] + r[k].r_offset; int t = ELF32_R_TYPE(r[k].r_info);
            if (q->st_shndx == SHN_COMMON) { objsz = (objsz + 31) & ~31u; q->st_value = objsz; memset(objw + (objsz >> 5), 1, (q->st_size + 31) >> 5); objsz += q->st_size; q->st_shndx = SHN_ABS; q->st_value += OBJ; }
            v = q->st_shndx == SHN_UNDEF ? ext(yn + q->st_name) : q->st_shndx == SHN_ABS ? q->st_value : at[q->st_shndx] + q->st_value;
            *(u32 *)(obj + (p - OBJ)) += t == R_386_32 ? v : v - p; if (t != R_386_32 && t != R_386_PC32 && t != R_386_PLT32) { printf("relocation %d\n", t); return 0; }
        }
    }
    u32 hsec = 0, hn = 0, ssec = 0, sn_ = 0;
    for (int i = 0; i < e->e_shnum; i++) if (at[i]) { if (!strcmp(sn + s[i].sh_name, "ygo_hooks")) hsec = at[i], hn = s[i].sh_size / 12; if (!strcmp(sn + s[i].sh_name, "host_sigs")) ssec = at[i], sn_ = s[i].sh_size / 16; }
#define O32(a) (*(u32 *)(obj + ((a) - OBJ)))
#define OSTR(a) ((char *)obj + ((a) - OBJ))
    for (u32 i = 0; i < hn && nhk < 64; i++) {
        struct hook *h = &hk[nhk++]; memset(h, 0, sizeof *h); h->addr = O32(hsec + 12 * i); h->fn = O32(hsec + 12 * i + 4); snprintf(h->name, 80, "%s", OSTR(O32(hsec + 12 * i + 8)));
        for (u32 k = 0; k < sn_; k++) if (O32(ssec + 16 * k) == h->fn) { h->s.fn = h->addr; h->s.conv = O32(ssec + 16 * k + 4); snprintf(h->ret, 24, "%s", OSTR(O32(ssec + 16 * k + 8))); h->s.ret = !strcmp(h->ret, "void") ? 0 : strstr(h->ret, "float") || strstr(h->ret, "double") ? 9 : parse(h->ret); static char b[2000]; snprintf(b, sizeof b, "%s", OSTR(O32(ssec + 16 * k + 12))); parse_args(b, &h->s); }
    }
    memcpy(obj0, obj, objsz); objd = 0; free(f); return nhk;
}

/* instructions */
#define DN (1 << 16)
static struct dins dc[2][DN]; static u32 da[2][DN];
static const struct dins *fetch(u32 ip) { struct dins *d = &dc[who][ip & (DN - 1)]; if (da[who][ip & (DN - 1)] != ip) { if (x86_decode(ip, d)) bad_at(ip, "undecodable"); da[who][ip & (DN - 1)] = ip; } return d; }
static u8 near_[TEXT], cov2[TEXT]; static u32 path[4096]; static int npath, closer;   /* how close a comparison that always goes one way got to the other; what runs that ended well went through */
static u8 *own, *cov;   /* by address in the text: 1 the function's own, 2 a helper; 1 ran, 2 not taken, 4 taken, 8 and 16 the same once this run went around a loop, 32 and 64 once it went around eight times, 128 ran after a loop */
static u8 times[TEXT]; static u32 timed[4096]; static int ntimed, later, round_;   /* how often a comparison came by in this run; some never went both ways after a loop; 0, 1 or 2 for how far around */
static int is_own(u32 ip) { return who && ip - OBJ < objsz ? 1 : who ? ip - IMG < TEXT && own[ip - IMG] == 2 : ip - IMG < TEXT && own[ip - IMG]; }

/* calls */
#define MAXC 600
struct call { u32 fn, a[24], h, esp, site, sn[4][16]; u8 sm[4][16]; int conv, n, wide, sz[24]; u8 out[24], wm[24][32]; };
static struct call C[MAXC]; static struct hook *F; static int steps, g_say; static u32 depth_, g_eo; static int g_moved;   /* guest_shift so far */
/* DEPTH=1: lists the calls where the callee's stack starts somewhere else than in the original */
static struct { u32 site, fn; int o, c; } DP[256]; static int nDP;
static struct { u32 site, fn, vo, vc; int i; } soft; static int nsoft;
static struct diff { char kind[16]; u32 site, fn, vo, vc; int k, i; } D; static int nD;
static struct { u32 at, a, b; u8 need, lop, sz, cc; } W[128]; static int nW;
static u32 g_at; static int g_hit;   /* AT=ADDR: shows the first runs that get there */
static u32 g_site, ncov; static int done_;
static void differ(const char *kind, int k, int i, u32 fn, u32 vo, u32 vc, int fatal) {
    if (!nD++) { snprintf(D.kind, 14, "%s", kind); D.site = g_site; D.fn = fn; D.vo = vo; D.vc = vc; D.k = k; D.i = i; }
    if (g_say) printf("    DIFF %s at %x: call %d of %x, %d: original %x c %x\n", kind, g_site, k, fn, i, vo, vc);
    if (fatal) stop(E_DIFF, "%s", kind);
}
static int pure_out(const struct call *q, int i) {   /* that argument is only written by the call */
    if (q->out[i]) return 1;
    if (q->conv == 2 && q->n == 3 && i && q->sz[1] == 4 && q->sz[2] == 4) return 1;   /* a picture's size */
    if (i == 0) switch (q->fn) { case 0x402850: return q->a[1] == 0; case 0x40e960: case 0x448b00: case 0x404300: case 0x40eed0: case 0x413890: case 0x486050: return 1; }
    return 0;
}
static u32 oa[MAXC][24];
#define SELF 0x5e1fu   /* top half of a value that means: this far into what the argument points at */
static int writes_at(u32 fn, int o);
static void leave(int k, int i, u32 p, int size) {   /* a call may have written where its argument points: on the stack */
    int mod = (mix(KEY(9, k, i) + g_seed) & 1) || pure_out(&C[k], i), max = size > 0 ? size : 64; if (max > 256) max = 256;
    u32 top = (p - SO < SSZ ? SO : SC) + SSZ - 0x1000;
    for (int o = 0; o < max && p + o < top; o++) {
        u32 a = p + o; if (size <= 0 && mod && !i && C[k].conv >= 2 && (a & (SSZ - 1)) < (g_eo & (SSZ - 1)) && writes_at(C[k].fn, o)) ; else if (who) { if ((smask(a) >> (a & 3) & 1) && !(size > 0 && mod)) continue; C[k].wm[i][o >> 3] |= 1 << (o & 7); } else if (size > 0 ? !(C[k].wm[i][o >> 3] >> (o & 7) & 1) : smask(a) >> (a & 3) & 1) continue;
        u64 key = KEY(M_OUT, k << 4 | (i & 15), o & ~3); u32 w = word_of(key); if (!(o & 3) || !o) note(key, size > 0 && size < 4 ? w & ((1 << 8 * size) - 1) : w, size > 0 && size < 4 ? size : 4);
        wrn(a, (w >> 10 == SELF << 6 ? p + ((w & 0x3fc) < (size > 0 ? size : 64) ? w & 0x3fc : 0) : w) >> 8 * (o & 3) & 255, 1);
        if (g_say > 1 && (o & 3) == 3) printf("      %x: %x (%d)\n", a & ~3, w, size);
    }
}
static struct { int what, k; u32 x; } P;   /* bits to flip for the original alone: 1 an argument of its own, 2 a call's answer */
static u32 answer(struct cpu *c, int k) {
    u64 key = KEY(M_RET, k, 0); u32 v = word_of(key); note(key, v, 4); if ((C[k].fn == 0x5cc5c3 || C[k].fn == 0x5cc5f4) && v > 255) v = v >> 16 & 7 ? v >> 8 & 255 : ~0u; /* reads a character */ if (C[k].fn == 0x5c4202) v &= 255;   /* lower case */
    if (C[k].fn == 0x5bddb0 && C[k].a[0]) v %= C[k].a[0];   /* random, below its argument */
    c->r[EAX] = !who && P.what == 2 && P.k == k ? v ^ P.x : v; c->r[ECX] = junk(k * 8 + 1); c->r[EDX] = junk(k * 8 + 2);
    if (C[k].wide) { key += 4; c->r[EDX] = word_of(key); note(key, c->r[EDX], 4); }
    return v;
}
/* What a call may change behind its caller's back: globals and fields that it, or anything it calls, writes and the caller
 * uses. In half the runs some of them get new values, so an old value kept where the original reads it again shows. */
#define GN (IMGEND - DATA)
#define ON 0x4000u
struct refs { u8 g[GN / 8 + 1], o[ON / 8 + 1], r[GN / 8 + 1]; int dense; };   /* bytes at fixed addresses, bytes at some offset, globals read */
static u32 (*bl)[3]; static int nbl; static int *bhead, *bnext;
static void mark(u8 *b, u32 n, u32 at, u32 len) { for (; len-- && at < n; at++) b[at >> 3] |= 1 << (at & 7); }
static void refs_of(u32 f, struct refs *e, int writes, u32 *todo, int *nt, u8 *vis) {
    int frame = img[f - IMG] == 0x55 && img[f - IMG + 1] == 0x8b && img[f - IMG + 2] == 0xec;
    for (int i = bhead[f - IMG]; i; i = bnext[i]) for (u32 p = bl[i - 1][0]; p < bl[i - 1][1];) {
        struct dins d; if (x86_decode(p, &d) || !d.len) break; p += d.len; int op = d.op, sz = op == 0xdd ? 8 : op == 0xd9 || op == 0xdb || op == 0xc7 && d.osz == 4 ? 4 : op == 0x0f ? 1 : op & 1 || op == 0x8f || op == 0xdf ? d.osz : 1;
        if (vis && (op == 0xe8 || op == 0xe9) && p + d.imm - IMG < TEXT && bhead[p + d.imm - IMG] && !vis[p + d.imm - IMG]) vis[p + d.imm - IMG] = 1, todo[(*nt)++] = p + d.imm;
        if (op == 0xa4 || op == 0xa5 || op == 0xaa || op == 0xab) { e->dense = 1; continue; }
        int w = op < 0x38 && (op & 7) < 2 || (op == 0x80 || op == 0x81 || op == 0x83) && d.reg != 7 || op >= 0x86 && op <= 0x89 || op == 0xc6 || op == 0xc7 || op == 0x8f || op == 0xa2 || op == 0xa3 || op == 0xc0 || op == 0xc1 || op >= 0xd0 && op <= 0xd3
            || (op == 0xf6 || op == 0xf7) && (d.reg == 2 || d.reg == 3) || (op == 0xfe || op == 0xff) && d.reg < 2 || (op == 0xd9 || op == 0xdb || op == 0xdd || op == 0xdf) && (d.reg == 2 || d.reg == 3 || d.reg == 7) || op == 0x0f && (d.op2 >= 0x90 && d.op2 < 0xa0 || d.op2 == 0x7e || d.op2 == 0x7f);
        if (op >= 0xa0 && op <= 0xa3) { mark(w || !writes ? e->g : e->r, GN, d.imm - DATA, op & 1 ? d.osz : 1); continue; }
        if (d.mod == 3 || d.mod == 0xff || d.fs || op == 0x8d) continue;
        if (d.base == 8) mark(w || !writes ? e->g : e->r, GN, d.disp - DATA, d.idx == 8 ? sz : 0x100); else if (d.base != ESP && !(frame && d.base == EBP) && (w || !writes)) mark(e->o, ON, d.disp, d.idx == 8 ? sz : 0x40);
    }
}
static struct eff { u32 fn; int ng, no, nr; u32 *g, *gm, *o, *r; u8 io[0x80], dio[8], *mg; } E[256]; static int nE; static int g_chg, g_nochg, g_wild;   /* WILD=1: a call may change every field the function uses. Gets further, but a difference may be a false one */
static struct eff *eff_of(u32 fn) {
    for (int i = 0; i < nE; i++) if (E[i].fn == fn) return &E[i];
    if (nE == 256 || fn - IMG >= TEXT || !bhead[fn - IMG]) return NULL;
    static struct refs mine, its; static u32 mfn; if (mfn != F->addr) { memset(&mine, 0, sizeof mine); refs_of(mfn = F->addr, &mine, 0, NULL, NULL, NULL); }
    static u32 todo[TEXT / 16]; u8 *vis = calloc(1, TEXT); int nt = 0, at = 0; memset(&its, 0, sizeof its); todo[nt++] = fn; vis[fn - IMG] = 1; while (at < nt) refs_of(todo[at++], &its, 1, todo, &nt, vis); free(vis);
    if (its.dense) mark(its.o, ON, 0, 0x100);
    struct eff *e = &E[nE++]; static struct refs direct; memset(&direct, 0, sizeof direct); refs_of(fn, &direct, 1, NULL, NULL, NULL); memcpy(e->dio, direct.o, sizeof e->dio); memcpy(e->io, its.o, sizeof e->io); e->mg = mine.g; e->fn = fn; e->ng = e->no = e->nr = 0; e->g = malloc(4 * GN / 4); e->gm = malloc(4 * GN / 4); e->o = malloc(4 * ON); e->r = malloc(4 * GN / 4);
#define HAS(b, i) ((b)[(i) >> 3] >> ((i) & 7) & 1)
    for (u32 a = 0; a < GN; a += 4) { int m = 0, q = 0; for (int j = 0; j < 4; j++) { m |= (HAS(its.g, a + j) & HAS(mine.g, a + j)) << j; q |= (HAS(its.r, a + j) | HAS(its.g, a + j)) & HAS(mine.g, a + j); } if (m) e->g[e->ng] = a + DATA, e->gm[e->ng++] = m; if (q) e->r[e->nr++] = a + DATA; }
    for (u32 o = 0; o < ON; o++) if ((g_wild || HAS(its.o, o)) & HAS(mine.o, o)) e->o[e->no++] = o;
    return e;
}
static int writes_at(u32 fn, int o) { struct eff *e = eff_of(fn); return e && o < 64 && HAS(e->dio, o); }
static void change_word(int k, u32 a, int m) {
    if (a - DATA >= GN && (a < 0x10000000 || a >> 31 || a - OBJ < OBJMAX) || on_stack(a) || (mix(KEY(11, k, a) + g_seed) & 3)) return;
    struct cell *c = find(a); u32 b = (m & 1 ? 255 : 0) | (m & 2 ? 0xff00 : 0) | (m & 4 ? 0xff0000 : 0) | (m & 8 ? 0xff000000 : 0), v = word_of(KEY(M_CHG, k, a));
#define HH(x) mix((u64)a << 32 | norm(x))
    hs ^= HH(c->init) ^ HH(c->v); c->v = (c->v & ~b) | (v & b); c->init = (c->init & ~b) | (v & b); hs ^= HH(c->init) ^ HH(c->v); c->wr &= ~m; c->lg = 0; c->ck = k + 1; c->cm = m;
    if (g_say) printf("      changes %x: %x (bytes %x)\n", a, c->v, m);
}
static void side_effects(int k, const u32 *a) {
    struct eff *e; if (!g_chg || !(e = eff_of(C[k].fn))) return;
    for (int i = 0; i < e->ng; i++) change_word(k, e->g[i], e->gm[i]);
    u32 p[64]; int np = 0; for (int i = 0; i < C[k].n; i++) p[np++] = a[i];
    for (int i = 0; i < e->nr && np < 64; i++) p[np++] = find(e->r[i])->v;
    for (int i = 0; i < np; i++) { u32 at = 0; int m = 0, seen = p[i] < 0x10000 || on_stack(p[i]); for (int j = 0; j < i; j++) seen |= p[j] == p[i]; if (seen) continue;
        if (p[i] - DATA < GN) for (u32 j = 0; j < 0x400; j += 4) { u32 x = (p[i] & ~3) + j; int m = 0; for (u32 q = x; q < x + 4; q++) if (q - p[i] < 0x400 && q - DATA < GN && HAS(e->io, q - p[i]) && HAS(e->mg, q - DATA)) m |= 1 << (q & 3); if (m) change_word(k, x, m); }
        for (int j = 0; j < e->no; j++) { u32 x = p[i] + e->o[j]; if ((x & ~3) != at) { if (m) change_word(k, at, m); at = x & ~3; m = 0; } m |= 1 << (x & 3); } if (m) change_word(k, at, m); }
}
static void c_calls(struct cpu *c, u32 fn, int conv, int n, const u32 *a, const int *sz, int wide) {
    if (!on_stack(c->r[ESP])) stop(E_TRAP, "stack too big");
    if (fn - IMG < TEXT && own[fn - IMG] == 2) {   /* a helper: runs for real */
        int nr = conv == 2 ? 1 : conv == 3 ? 2 : 0; if (nr > n) nr = n; if (conv == 1) stop(E_SKIP, "helper %x", fn);
        for (int i = 0; i < nr; i++) c->r[i ? EDX : ECX] = a[i]; for (int i = n; i-- > nr;) push(c, a[i]); push(c, c->eip); c->eip = fn; return; }
    if (nC == MAXC) stop(E_LONG, "too many calls");
    if (n > 24) n = 24;
    struct call *q = &C[nC]; q->esp = depth_ - g_moved + 4 * (n - (conv == 2 ? n > 0 : conv == 3 ? n < 2 ? n : 2 : 0)) + 4; q->fn = fn; q->conv = conv; q->n = n; q->wide = wide; q->h = hs; int ns = 0;
    for (int i = 0; i < n; i++) {
        q->a[i] = a[i]; q->sz[i] = sz ? sz[i] : -1; q->out[i] = 0; if (on_stack(a[i]) && q->sz[i] > 0) { q->out[i] = 1; for (int o = 0; o < q->sz[i] && o < 64; o++) if (smask(a[i] + o) >> (a[i] + o & 3) & 1) q->out[i] = 0; } if (!on_stack(a[i]) || q->sz[i] <= 0 || ns == 4) continue;
        for (int w = 0; w < 16; w++) { u32 p = a[i] + 4 * w; q->sm[ns][w] = 0; if (4 * w + 4 <= q->sz[i] && !(p & 3) && (p & (SSZ - 1)) < SSZ - 4) { q->sm[ns][w] = smask(p); u32 *st; q->sn[ns][w] = *sword(p, &st); } }
        ns++;
    }
    if (g_say) { printf("  c %d: %x(", nC, fn); for (int i = 0; i < n; i++) printf("%s%x", i ? ", " : "", a[i]); printf(")"); }
    for (int i = 0; i < n; i++) if (on_stack(a[i])) { memset(q->wm[i], 0, 32); leave(nC, i, a[i], q->sz[i]); }
    if (fn == 0x5c4fb9 || fn == 0x5c7031) { nC++; stop(E_THREW, "throws"); } u32 v = answer(c, nC++); if (g_say) printf(" = %x\n", v); side_effects(nC - 1, a);
}
/* which bits of its arguments and its answer matter to anyone */
struct need { u32 fn, ret, n, a[24]; }; static struct need *N; static int nN;
static struct need *need_of(u32 fn) { int l = 0, h = nN; while (l < h) { int m = (l + h) / 2; if (N[m].fn < fn) l = m + 1; else h = m; } return l < nN && N[l].fn == fn ? &N[l] : NULL; }
static u32 SA[NR][MAXC][24], SR[NR][4]; static int g_slow;
/* KNOWN=FILE: "SITE ARG MASK" lines, bits of an argument at one call that the original leaves to chance */
static struct { u32 site, arg, mask; } KN[500]; static int nKN = -1;
static u32 known(u32 site, int i) { if (nKN < 0) { nKN = 0; FILE *f = getenv("KNOWN") ? fopen(getenv("KNOWN"), "r") : NULL; char l[300]; while (f && nKN < 500 && fgets(l, sizeof l, f)) if (sscanf(l, "%x %u %x", &KN[nKN].site, &KN[nKN].arg, &KN[nKN].mask) == 3) nKN++; if (f) fclose(f); } for (int q = 0; q < nKN; q++) if (KN[q].site == site && (int)KN[q].arg == i) return KN[q].mask; return ~0u; }
static u32 arg_mask(u32 fn, int n, int i) { struct need *d = need_of(fn); if (d && (int)d->n == n) return d->a[i]; if (d && (int)d->n == n - 1 && i) return i == 1 ? 0 : d->a[i - 1]; /* a method called with junk in edx */ struct sig *g = sig_of(fn); return g && g->n == n ? g->w[i] == 1 ? 0xff : g->w[i] == 2 ? 0xffff : ~0u : ~0u; }
static void o_calls(struct cpu *c, u32 fn) {   /* at its first instruction, the return address on the stack */
    u32 sp = c->r[ESP], ret = rd32(sp); g_site = ret; if (!on_stack(sp)) stop(E_TRAP, "stack too big");
    if (iC >= nC) { if (g_say) printf("  o %d: %x\n", iC, fn); differ("MORE CALLS", iC, 0, fn, fn, 0, 1); }
    struct call *q = &C[iC]; u32 a[24]; if (g_say) { printf("  o %d: %x(", iC, fn); }
    int nr = q->conv == 2 ? 1 : q->conv == 3 ? 2 : 0; if (nr > q->n) nr = q->n;
    for (int i = 0; i < q->n; i++) a[i] = i < nr ? c->r[i ? EDX : ECX] : rd32(sp + 4 + 4 * (i - nr));
    if (g_say) { for (int i = 0; i < q->n; i++) printf("%s%x", i ? ", " : "", a[i]); printf(") from %x\n", ret); }
    if (fn == q->fn && g_eo - sp != q->esp && (ret == SENT || ret - F->addr < 0x8000)) { int d = 0; while (d < nDP && (DP[d].site != ret || DP[d].c != (int)q->esp || DP[d].o != (int)(g_eo - sp))) d++; if (d == nDP && d < 256) DP[nDP++] = (typeof(DP[0])){ ret, fn, g_eo - sp, q->esp }; }
    q->site = ret; if (fn != q->fn) differ("CALL", iC, 0, fn, fn, q->fn, 1);
    int ns = 0; if (g_slow) memcpy(SA[g_log][iC], a, sizeof a);
    for (int i = 0; i < q->n; i++) {
        if (g_slow) continue;
        u32 m = arg_mask(fn, q->n, i), kn = known(ret, i); m &= kn;
        if (norm(a[i]) != norm(q->a[i]) && ((a[i] ^ q->a[i]) & m)) differ(((a[i] ^ q->a[i]) & 0xff) == 0 ? "ARG HIGH" : "ARG", iC, i, fn, a[i], q->a[i], 1);
        if (m == ~0u && on_stack(a[i]) && !on_stack(q->a[i])) differ("ARG", iC, i, fn, a[i], q->a[i], 1);
        if (!on_stack(q->a[i]) || q->sz[i] <= 0 || ns == 4) continue;
        for (int w = 0; w < 16; w++) { u32 p = a[i] + 4 * w; if (q->sm[ns][w] != 15 || (p & 3) || smask(p) != 15) continue; u32 *st, v = *sword(p, &st); if (norm(v) != norm(q->sn[ns][w]) && !pure_out(q, i)) { if (!nsoft++) soft = (typeof(soft)){ ret, fn, v, q->sn[ns][w], i << 8 | w }; if (g_say) printf("    in %x: %x %x\n", i << 8 | w, v, q->sn[ns][w]); } }
        ns++;
    }
    if (hs != q->h && !g_slow) differ("STORED", iC, 0, fn, hs, q->h, 0);
    for (int i = 0; i < q->n; i++) { oa[iC][i] = a[i]; if (on_stack(a[i])) leave(iC, i, a[i], q->sz[i]); }
    if (fn == 0x5c4fb9 || fn == 0x5c7031) { iC++; stop(E_THREW, "throws"); } answer(c, iC++); side_effects(iC - 1, a); c->r[ESP] = sp + 4 + (q->conv == 1 ? 0 : 4 * (q->n - nr)); c->eip = ret;
}
static double fp_out(struct cpu *c) { return c->st[c->top & 7]; }
static void ext_call(struct cpu *c, u32 at) {
    u32 sp = c->r[ESP], ret = rd32(sp); const char *n = ex[(at - EXT) / 16].name; u32 a = rd32(sp + 4), b = rd32(sp + 8), d = rd32(sp + 12), v = 0;
#define IS(x) !strcmp(n, x)
    if (IS("guest_call") || IS("guest_call64")) {
        u32 p = rd32(sp + 16), z = rd32(sp + 20), x[24]; int s[24]; if (d > 24) stop(E_SKIP, "%u arguments", d);
        for (u32 i = 0; i < d; i++) x[i] = rd32(p + 4 * i), s[i] = rd32(z + 4 * i);
        c->r[ESP] = sp + 4; c->eip = ret; c_calls(c, a, b, d, x, s, n[10] != 0); return;
    } else if (IS("guest_frame")) v = g_eo - depth_;
    else if (IS("guest_args")) v = g_eo + 4;
    else if (IS("guest_shift")) g_moved += (int)a;
    else if (IS("memcpy") || IS("memmove")) { if (d > 20000) stop(E_LONG, "copies %u", d); v = a; if (a <= b || a >= b + d) for (u32 i = 0; i < d; i++) wr8(a + i, rd8(b + i)); else for (u32 i = d; i--;) wr8(a + i, rd8(b + i)); }
    else if (IS("memset")) { if (d > 100000) stop(E_LONG, "fills %u", d); v = a; for (u32 i = 0; i < d; i++) wr8(a + i, b); }
    else if (IS("strlen")) { while (rd8(a + v)) if (++v > 20000) stop(E_LONG, "strlen"); }
    else if (IS("strcmp") || IS("memcmp") || IS("strncmp")) { int st = n[0] == 's'; u32 lim = IS("strcmp") ? 20000 : d; for (u32 i = 0; i < lim; i++) { int x = rd8(a + i), y = rd8(b + i); if (x != y) { v = x < y ? -1 : 1; break; } if (st && !x) break; } }
    else if (IS("strcpy")) { v = a; for (u32 i = 0;; i++) { u8 x = rd8(b + i); wr8(a + i, x); if (!x) break; if (i > 20000) stop(E_LONG, "strcpy"); } }
    else if (IS("__divdi3") || IS("__moddi3") || IS("__udivdi3") || IS("__umoddi3")) { u64 x = (u64)b << 32 | a, y = (u64)rd32(sp + 16) << 32 | d, r; if (!y || n[2] != 'u' && (int64_t)y == -1 && x == 1ull << 63) yfatal("divide"); r = IS("__divdi3") ? (int64_t)x / (int64_t)y : IS("__moddi3") ? (int64_t)x % (int64_t)y : IS("__udivdi3") ? x / y : x % y; c->r[EDX] = r >> 32; v = r; }
    else if (IS("floor") || IS("ceil") || IS("sqrt") || IS("sin") || IS("cos") || IS("tan") || IS("atan") || IS("fabs") || IS("exp") || IS("log")) { u64 x = rd64(sp + 4); double y; memcpy(&y, &x, 8); fpush(c, IS("floor") ? floor(y) : IS("ceil") ? ceil(y) : IS("sqrt") ? sqrt(y) : IS("sin") ? sin(y) : IS("cos") ? cos(y) : IS("tan") ? tan(y) : IS("atan") ? atan(y) : IS("fabs") ? fabs(y) : IS("exp") ? exp(y) : log(y)); }
    else if (IS("atan2l")) { double y = ld80(sp + 4); double z = ld80(sp + 16); fpush(c, atan2(y, z)); }
    else if (IS("sqrtl") || IS("floorl") || IS("ceill") || IS("fabsl") || IS("sinl") || IS("cosl")) { double y = ld80(sp + 4); fpush(c, n[0] == 'f' ? n[1] == 'l' ? floor(y) : fabs(y) : n[0] == 'c' ? n[1] == 'e' ? ceil(y) : cos(y) : n[1] == 'q' ? sqrt(y) : sin(y)); }
    else stop(E_SKIP, "calls %s", n);
    c->r[EAX] = v; c->r[ESP] = sp + 4; c->eip = ret;
}
static void go(struct cpu *c) {
    for (u32 low = c->r[ESP];;) {
        u32 ip = c->eip;
        { u32 sp = c->r[ESP]; if (sp > low && sp - low < 0x4000) for (; low < sp; low += 4) { u32 *st, *v = sword(low, &st); *st = gen << 4; *v = junk(low); } low = sp; }
        if (!is_own(ip)) {
            if (ip == SENT) return;
            if (who) { if (ip < EXT || ip >= EXT + 16u * nex) bad(c, "C version jumps out"); ext_call(c, ip); } else o_calls(c, ip);
            continue;
        }
        const struct dins *d = fetch(ip); int j = d->op >= 0x70 && d->op <= 0x7f ? d->op & 15 : d->op == 0x0f && d->op2 >= 0x80 && d->op2 <= 0x8f ? d->op2 & 15 : -1;
        if (++steps > 60000) stop(E_LONG, "too long");
        if (d->rep && c->r[ECX] > 30000 && d->op >= 0xa4 && d->op <= 0xad && d->op != 0xa6 && d->op != 0xa7) stop(E_LONG, "long rep");
        c->ieip = ip;
        if (who) {
            exec(c, d);
            if (d->op == 0xe8) for (int i = 0; i < nhk; i++) if (hk[i].fn == c->eip) {   /* another function of the same file */
                u32 sp = c->r[ESP], ret = rd32(sp), a[24]; struct sig *g = &hk[i].s; int nr = g->conv == 2 ? 1 : g->conv == 3 ? 2 : 0; if (nr > g->n) nr = g->n;
                for (int q = 0; q < g->n; q++) a[q] = q < nr ? c->r[q ? EDX : ECX] : rd32(sp + 4 + 4 * (q - nr));
                c->r[ESP] = sp + 4 + (g->conv == 1 ? 0 : 4 * (g->n - nr)); c->eip = ret; c_calls(c, hk[i].addr, g->conv, g->n, a, NULL, g->ret == 8); break;
            }
            continue;
        }
        if (ip == g_at) { g_hit = 1; if (g_say) { printf("  at %x:", ip); for (int i = 0; i < 8; i++) printf(" %x", c->r[i]); puts(""); } }
        u8 *v = &cov[ip - IMG]; if (!(*v & 1)) *v |= 1, ncov++; if (round_ && !(*v & 128)) *v |= 128, ncov++;
        if (j < 0) { int call = d->op == 0xe8 ? 1 : d->op == 0xff && d->reg == 2 ? 2 : 0; exec(c, d); if (call == 2 && is_own(c->eip) || call && c->eip == F->addr) o_calls(c, c->eip); continue; }
        u8 lop = c->lop, lz = c->lsz; u32 la = c->la, lb = c->lb; exec(c, d); int t = c->eip != ip + d->len || !d->imm; if (!(*v & (t ? 4 : 2))) *v |= t ? 4 : 2, ncov++; int nth = times[ip - IMG]; if (nth > 7) round_ = 2; else if (nth && !round_) round_ = 1; int up = 2 * round_, one_ = !(*v & (t ? 2 : 4) << up); if (!nth && ntimed < 4096) timed[ntimed++] = ip - IMG; if (ntimed < 4096 && nth < 255) times[ip - IMG]++; if (up && !(*v & (t ? 4 : 2) << up)) *v |= (t ? 4 : 2) << up, ncov++; if (npath < 4096) path[npath++] = (ip - IMG) << 1 | t;
        if (!(*v & (t ? 2 : 4)) && lop != L_NONE) { u32 x = la, y = lb, z = lop == L_LOGIC ? x & y : (int)(x - y) < 0 ? y - x : x - y; int g = lop == L_LOGIC ? __builtin_popcount(z) : z ? 32 - __builtin_clz(z) : 0; if (g < near_[ip - IMG]) near_[ip - IMG] = g, closer = 1; }
        int sw = !done_ && (j == 6 || j == 7) && lop == L_SUB && lb < 0x400 && lb > 1 && (*v & 6) == 6; if (nW < 128 && lop != L_NONE && (sw || !(*v & (t ? 2 : 4)) || one_)) { int k = 0; while (k < nW && W[k].at != ip) k++; if (k == nW || rnd() % 4 == 0) { if (k == nW) nW++; W[k].at = ip; W[k].a = la; W[k].b = lb; W[k].need = t; W[k].lop = sw ? 0xff : lop; W[k].sz = lz; W[k].cc = j; } }
    }
}
static u32 g_ret[2][3]; static double g_fp[2];
static int one(int w, u32 garb) {   /* 0 or how it ended */
    who = w; g_garb = garb; steps = 0; hs = 0; nl[w] = 0; if (w) nC = 0; else iC = 0; nL = w ? nL : 0; nW = w ? nW : 0; g_site = 0; round_ = 0; while (ntimed) times[timed[--ntimed]] = 0;
    struct cpu *c = &g_cpu; memset(c, 0, sizeof *c); c->fcw = 0x27f; memset(c->tag, 1, 8); c->fs = FS; c->fl = 2;
    for (int i = 0; i < 8; i++) c->r[i] = junk(0x100000 + i);
    u32 top = (w ? SC : SO) + SSZ - 0x1000; int e = setjmp(g_jb); if (e == E_THREW) { memset(g_ret[w], 0, sizeof g_ret[w]); g_fp[w] = 0; return 0; } if (e) return e;
    struct sig *s = &F->s; int nr = s->conv == 2 ? 1 : s->conv == 3 ? 2 : 0; if (nr > s->n) nr = s->n;
    for (int i = s->n; i-- > 0;) { u64 key = KEY(M_ARG, 0, i * 4); u32 v = word_of(key); if (s->w[i] == 1) v &= 255; if (s->w[i] == 2) v &= 65535; note(key, v, s->w[i]); if (!who && P.what == 1 && P.k == i) v ^= P.x; if (i < nr) c->r[i ? EDX : ECX] = v; else { wr32(top - 4 * (s->n - i), v); if (w) wr32(SO + SSZ - 0x1000 - 4 * (s->n - i), v); } }
    g_moved = 0; c->r[ESP] = top - 4 * (s->n - nr) - 4; if (!w) g_eo = c->r[ESP]; else g_eo = SO + SSZ - 0x1000 - 4 * (s->n - nr) - 4; wr32(c->r[ESP], SENT); c->eip = w ? F->fn : F->addr;
    go(c); g_ret[w][0] = c->r[EAX]; g_ret[w][1] = c->r[EDX]; g_ret[w][2] = c->r[ESP] - (top - 4 * (s->n - nr) - 4); g_fp[w] = fp_out(c); return 0;
}
static int cells(int a) {   /* what a wrote and the other one has different */
    struct cell *T = H2[a]; int n = nl[a];
    for (int i = 0; i < n; i++) { struct cell *c = &T[lst[a][i]]; if (!c->wr) continue; who = !a; struct cell *d = NULL; u32 h = (c->a * 2654435761u) >> 17; for (;; h = (h + 1) & (HN - 1)) { struct cell *q = &H2[!a][h]; if (q->gen != gen) break; if (q->a == c->a) { d = q; break; } }
        u32 v = d ? d->v : c->init; if (norm(v) != norm(c->v)) { differ("MEM", 0, 0, c->a, a ? v : c->v, a ? c->v : v, 0); return 1; } }
    return 0;
}
/* again with several kinds of junk: what differs only where the original has junk doesn't count */
static struct { u32 a, g, v[NR]; } SM[1 << 14]; static u32 sg;
static int same(u32 *v, u32 m, const char *kind, int k, int i, u32 fn, u32 site) {   /* 0 and 1 the C version's, the others the original's */
    u32 j = 0; if (m == ~0u) for (int q = 0; q < NR; q++) v[q] = norm(v[q]); for (int q = 3; q < NR; q++) j |= v[2] ^ v[q];
    u32 d = ((v[0] ^ v[2]) | (v[0] ^ v[1])) & ~j & m; if (!d) return 1;
    nD = 0; g_site = site; char t[14]; snprintf(t, 14, "%s%s", kind, (v[0] ^ v[1]) & ~j & m ? "*" : ""); differ(t, k, i, fn, v[2], v[0], 0); return 0;
}
static void clean(void) { if (objd) memcpy(obj, obj0, objsz), objd = 0; if (!++gen || gen >> 28) { gen = 1; memset(H2, 0, sizeof H2); memset(ss, 0, sizeof ss); } }
static int slow(void) {   /* E_OK if it was only junk */
    static const u32 G[NR] = { 0, ~0u, 0, ~0u, 0x1111, 0x2222, 0x3333 }; int r = E_DIFF, say = g_say; static u32 site[MAXC]; int calls = -1; struct diff keep = D; g_say = 0; g_slow = 1;
    for (int j = 0; j < NR; j++) {
        clean(); g_log = j; nWL[j] = 0; int e = one(j < 2, G[j]); g_log = -1; if (e) goto out;
        if (j < 2) for (int k = 0; k < nC; k++) memcpy(SA[j][k], C[k].a, sizeof C[k].a); if (j && nC != calls || j > 1 && iC != calls) goto out; calls = nC;
        SR[j][0] = g_ret[j < 2][0]; SR[j][1] = g_ret[j < 2][1]; SR[j][2] = g_ret[j < 2][2];
    }
    g_slow = 0;
    int at[NR] = { 0 };
    for (int k = 0; k <= calls; k++) {
        static u32 touched[1 << 13]; int nt = 0; if (k == 0 && !++sg) sg = 1, memset(SM, 0, sizeof SM);
        for (int j = 0; j < NR; j++) for (; at[j] < nWL[j] && WL[j][at[j]].k == k; at[j]++) {
            u32 a = WL[j][at[j]].a, h = (a * 2654435761u) >> 18; int left_ = 1 << 14; while (SM[h].g == sg && SM[h].a != a && --left_) h = (h + 1) & ((1 << 14) - 1); if (!left_) goto out;
            if (SM[h].g != sg) { SM[h].g = sg; SM[h].a = a; u32 v = word_of(a); for (int q = 0; q < NR; q++) SM[h].v[q] = v; }
            SM[h].v[j] = WL[j][at[j]].v; if (nt == 1 << 13) goto out; touched[nt++] = h;
        }
        for (int t = 0; t < nt; t++) { u32 v[NR]; memcpy(v, SM[touched[t]].v, sizeof v); if (!same(v, ~0u, k < calls ? "STORED" : "MEM", k, 0, SM[touched[t]].a, k ? C[k - 1].site : 0)) { r = E_DIFF; keep = D; goto out; } }
        if (k < calls) for (int i = 0; i < C[k].n; i++) { u32 v[NR]; for (int q = 0; q < NR; q++) v[q] = SA[q][k][i]; u32 m = arg_mask(C[k].fn, C[k].n, i) & known(C[k].site, i); int st = on_stack(v[0]); for (int q = 1; q < NR; q++) if (on_stack(v[q]) != st) st = 2; if (!same(v, m, "ARG", k, i, C[k].fn, C[k].site) || st == 2 && m == ~0u) { keep = D; goto out; } }
    }
    { u32 v[NR]; int rr = F->s.ret; struct need *d = need_of(F->addr); u32 m = rr == 0 || rr == 9 ? 0 : rr == 1 ? 255 : rr == 2 ? 65535 : ~0u; if (d) m &= d->ret;
      for (int q = 0; q < NR; q++) v[q] = SR[q][0]; if (!same(v, m, "RETURNED", 0, 0, 0, 0)) { keep = D; goto out; }
      if (rr == 8) { for (int q = 0; q < NR; q++) v[q] = SR[q][1]; if (!same(v, ~0u, "RETURNED", 0, 1, 0, 0)) { keep = D; goto out; } }
      if (!strcmp(keep.kind, "POPS") || !strcmp(keep.kind, "RETURNED") && rr == 9) goto out; }
    r = E_OK;
out: g_slow = 0; g_say = say; D = keep; if (say) printf("  slowly: %s %x %x\n", r ? D.kind : "same", D.vo, D.vc); return r;
}
static int fast(u32 garb);
/* call sites the original never gets past cleanly: the C version probably passes the wrong number of arguments there */
static int g_oonly; static struct { u32 at; int ok, no; } CS[512]; static int nCS;
static void sites(int e) { if (e != E_OK && !(e == E_TRAP && g_oonly)) return; for (int k = 0; k < iC && k < nC; k++) { u32 a = C[k].site; int i = 0; while (i < nCS && CS[i].at != a) i++; if (i == 512) continue; if (i == nCS) CS[nCS++].at = a; if (e == E_OK) CS[i].ok++; else CS[i].no++; } }
static int both(u32 garb) { int e = fast(garb); return e == E_DIFF ? slow() : e; }
static int fast(u32 garb) {   /* E_OK, or E_DIFF with D */
    clean(); g_seed = g_in.seed; g_mode = g_seed & 3; g_chg = g_nochg ? 0 : mix(g_seed ^ 0xca11) & 1; nD = 0; nL = nW = 0;
    int e = one(1, garb); if (g_say) printf("  c ended: %d %s\n", e, e ? g_why : ""); if (e && e != E_TRAP && e != E_LONG) return e;
    char why[200]; if (e) strcpy(why, g_why); int k = one(0, garb); if (g_say) printf("  o ended: %d %s\n", k, k ? g_why : "");
    if (e == E_TRAP && !strncmp(why, "stack addr", 10)) return e;
    if (k == E_DIFF) return e && !strcmp(D.kind, "MORE CALLS") ? e : k;   /* a C version that got stuck isn't compared any further than that */
    if (e == E_TRAP && !strncmp(why, "stack addr", 10) || k == E_TRAP && !strncmp(g_why, "stack addr", 10)) return E_TRAP;
    if (e || k) { if ((e == E_TRAP) != (k == E_TRAP) && e != E_LONG && k != E_LONG) { g_site = g_cpu.ieip; if (!e) { if (g_say) printf("  only the original reads there\n"); g_oonly = 1; return E_TRAP; } differ("CRASH", iC, 0, 0, k, e, 0); return E_DIFF; } if (!nD) return e ? e : k; return E_DIFF; }
    g_site = 0; if (iC < nC) differ("FEWER CALLS", iC, 0, C[iC].fn, 0, C[iC].fn, 0);
    int r = F->s.ret; if (r && r < 9) { u32 m = r == 1 ? 255 : r == 2 ? 65535 : ~0u; struct need *d = need_of(F->addr); if (d) m &= d->ret; if (((g_ret[0][0] ^ g_ret[1][0]) & m) && (m != ~0u || norm(g_ret[0][0]) != norm(g_ret[1][0]))) differ("RETURNED", 0, 0, 0, g_ret[0][0], g_ret[1][0], 0); if (r == 8 && g_ret[0][1] != g_ret[1][1]) differ("RETURNED", 0, 1, 0, g_ret[0][1], g_ret[1][1], 0); }
    if (r == 9 && !(fabs(g_fp[0] - g_fp[1]) <= 1e-5 * fabs(g_fp[0]) || g_fp[0] != g_fp[0])) differ("RETURNED", 0, 0, 0, (int)g_fp[0], (int)g_fp[1], 0);
    struct sig *s = &F->s; int nr = s->conv == 2 ? 1 : s->conv == 3 ? 2 : 0; if (nr > s->n) nr = s->n; u32 pops = 4 + (s->conv == 1 ? 0 : 4 * (s->n - nr)); if (g_ret[0][2] && g_ret[0][2] != pops) differ("POPS", 0, 0, 0, g_ret[0][2], pops, 0);
    if (!cells(0)) cells(1);
    return nD ? E_DIFF : E_OK;
}
static int flips(int k, u32 a, u32 b) { struct cpu c = { 0 }; if (W[k].lop != L_SUB && W[k].lop != L_LOGIC) return 1; setlazy(&c, W[k].lop, a, b, W[k].lop == L_SUB ? a - b : a & b, W[k].sz); return cond(&c, W[k].cc) != W[k].need; }
static void set_in(struct in *q, const struct rl *l, u32 v) {
    if (on_stack(v)) { u32 k = l->key >> 32, d = v - oa[(k & 0xffffff) >> 4 < MAXC ? (k & 0xffffff) >> 4 : 0][k & 15]; if (k >> 24 != M_OUT || l->size != 4 || d >= 0x400) return; v = SELF << 16 | d; }
    int i = 0; while (i < q->n && (q->o[i].key != l->key || q->o[i].size != l->size)) i++; if (i == 48) i = rnd() % 48; if (i == q->n) q->n++; q->o[i] = (struct ov){ l->key, v, l->size }; }
static u32 g_nopage;
static void change(struct in *q) {
    if (g_nopage && nL && rnd() % 3) { int c[32], n = 0; for (int i = 0; i < nL && n < 32; i++) if (L[i].size == 4 && g_nopage - L[i].v < 0x3000) c[n++] = i; if (n) { set_in(q, &L[c[rnd() % n]], 0x10000000 + rnd() % 0x5f000 * 0x1000); return; } }
    if (!nL) { q->seed = rnd(); return; }
    if (nW && rnd() % 5) {
        int k = rnd() % nW; u32 a = W[k].a, b = W[k].b, m = mask(W[k].sz); int side = W[k].lop == 0xff ? 0 : rnd() & 1; u32 from = side ? b : a, T = 0; int ok = 0;
        for (int t = 0; t < 12 && !ok; t++) {
            u32 o = side ? a : b;
            if (W[k].lop == L_LOGIC) { if (a == b) T = t < 4 ? 0 : t & 1 ? rnd() & 7 : 1u << rnd() % 32; else T = t & 1 ? from | o : t & 2 ? from & ~o : from | (1u << rnd() % 32 & o); }
            else T = t < 4 ? o + rnd() % 3 - 1 : t < 8 ? rnd() % ((o & 1023) + 2) : t < 10 ? from ^ topbit(W[k].sz) : rnd() & 255;
            if (W[k].lop == 0xff) T = rnd() % (b + 1);
            T &= m; if (T == from) continue;
            ok = W[k].lop == 0xff ? 1 : W[k].lop == L_LOGIC && a == b ? flips(k, T, T) : flips(k, side ? a : T, side ? T : b);
        }
        if (ok) {
            int c[64], n = 0, how = rnd() % 4; u32 nv[64];
            for (int i = 0; i < nL && n < 64; i++) {
                static const u32 mk[] = { ~0u, 0xffff, 0xff, 0xfff }; u32 v = L[i].v, z = L[i].size == 4 ? ~0u : (1u << 8 * L[i].size) - 1, x = 0, k2 = mk[rnd() & 3]; int hit = 1, d = (int)(from - (v & k2)), sh = rnd() % 32, r = rnd() % 4;
                if (how < 2 && (v & m) == from) x = (v & ~m) | T; else if (how == 2 && d > -0x1000 && d < 0x1000) x = (v & ~k2) | ((T - d) & k2); else if (how == 3 && r == 0 && from && (v >> sh & m) == from) x = (v & ~(m << sh)) | T << sh;
                else if (how == 3 && r == 1 && from < 0x10000 && from) { u32 f = from < 2 ? 1 : (2u << 31 - __builtin_clz(from)) - 1; int s2 = 0; while (s2 < 32 && (v >> s2 & f) != from) s2++; if (s2 < 32) x = (v & ~(f << s2)) | (T & f) << s2; else hit = 0; }
                else if (how == 3 && r == 2 && v && from == v * (from / v) && from / v > 1 && from / v < 0x1000) x = T / (from / v); else if (how == 3 && r == 3 && from == 0) x = rnd() & 1 ? 1u << sh : v ^ 1u << sh; else hit = 0;
                if (hit) { c[n] = i; nv[n++] = x & z; }
            }
            if (n) { int i = rnd() % n; set_in(q, &L[c[i]], nv[i]); return; }
        }
    }
    const struct rl *l = &L[rnd() % nL]; int r = rnd() % 12;
    if (l->size == 4 && rnd() % 8 == 0) for (int i = 0; i < nL; i++) if (L[i].key == l->key - 4 && L[i].v > 0xffff) { set_in(q, l, L[i].v + 4 * (rnd() % 48)); return; } set_in(q, l, r < 2 ? 0 : r < 4 ? 1 + rnd() % 7 : r < 5 ? -1 : r < 7 && nK ? K[rnd() % nK] + rnd() % 3 - 1 : r < 8 ? l->v + rnd() % 3 - 1 : r < 9 ? l->v ^ 1u << rnd() % 32 : r < 10 ? 0x10000000 + rnd() % 0x5f000 * 0x1000 : r < 11 ? rnd() & 255 : rnd());
}
static void tell(const struct in *q) { printf("      -r \"%x 1", q->seed); for (int i = 0; i < q->n; i++) printf(" %llx:%d=%x", (unsigned long long)q->o[i].key, q->o[i].size, q->o[i].v); printf("\"\n"); }
static double now(void) { struct timespec t; clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static double g_secs = 3; static int g_runs = 20000, g_v; static const char *g_one;
static void helper(u32 a, u32 n) { memset(own + (a - IMG), 2, n); }
static void prepare(void) {
    memset(own, 0, TEXT); memset(cov, 0, TEXT); memset(cov2, 0, TEXT); memset(near_, 99, TEXT); memset(da, 0xff, sizeof da); nK = 0; who = 0; gen++;
    static const u32 h[][2] = { {0x5c3e40,39},{0x5c4ed0,104},{0x5c4f40,52},{0x5c5000,170},{0x5c5bc0,178},{0x5ca170,117},{0x5ce560,31}, {0x5c60ec,31} }; for (int i = 0; i < 8; i++) if (h[i][0] != F->addr) helper(h[i][0], h[i][1]);
    static u32 chk; if (!chk) for (u32 a = 0; a < TEXT - 8 && !chk; a++) if (!memcmp(img + a, "\x51\x3d\x00\x10\x00\x00", 6)) chk = IMG + a; if (chk && chk != F->addr) helper(chk, 0x2f);
    for (int i = 0; i < nbl; i++) if (bl[i][2] == F->addr) memset(own + (bl[i][0] - IMG), 1, bl[i][1] - bl[i][0]);
    for (int i = 0; i < nbl; i++) if (bl[i][2] == F->addr) for (u32 p = bl[i][0]; p < bl[i][1];) { struct dins d; if (x86_decode(p, &d)) break; int alu1 = d.op < 0x40 && (d.op & 7) >= 4 && (d.op & 7) < 6 || d.op == 0x81 || d.op == 0x83 || d.op == 0xa9 || d.op == 0xa8 || d.op == 0xf7 && d.reg == 0 || d.op == 0xf6 && d.reg == 0 || d.op == 0x80; if (alu1 && nK < 4000) K[nK++] = d.op == 0x83 ? (u32)(int8_t)d.imm : d.imm; p += d.len ? d.len : 1; }
    depth_ = x86_frame_depth(F->addr);
}
static void left(char *o, int max, int *all) {
    int n = 0; *o = 0; done_ = 1; later = 0; *all = 0; char *s = o;
    for (int i = 0; i < nbl; i++) if (bl[i][2] == F->addr) for (u32 p = bl[i][0]; p < bl[i][1];) {
        struct dins d; if (x86_decode(p, &d) || !d.len) break; u8 v = cov[p - IMG]; int j = d.op >= 0x70 && d.op <= 0x7f || d.op == 0x0f && d.op2 >= 0x80 && d.op2 <= 0x8f;
        if (p == bl[i][0] && !(v & 1)) { done_ = 0; n++; if (o - s < max - 20) o += sprintf(o, " %x", p); } if (j) { *all += 2; if ((v & 24) && (v & 24) != 24 || (v & 96) && (v & 96) != 96) later++; if (v & 1 && (v & 6) != 6) { done_ = 0; n++; if (o - s < max - 20) o += sprintf(o, " %x%c", p, v & 4 ? '-' : '+'); } }
        p += d.len; }
    *all = n;
}
static int overlap(void) {   /* made-up things lying across each other */
    for (int i = 0; i < nL; i++) if (L[i].size == 4 && L[i].v - 0x10000 < 0x7fff0000u) for (int j = 0; j < i; j++) if (L[j].size == 4 && L[j].v != L[i].v && L[j].v - L[i].v + 0x800 < 0x1000 && L[j].v > 0xfffff) return 1;
    return 0;
}
static FILE *g_probe;
static void probe(void) {   /* after a run without a difference: do these bits matter? */
    struct sig *s = &F->s; int n = s->n + nC; if (!n) return; int t = rnd() % n; static const u32 M[] = { 0xff, 0xff00, 0xffff0000 }; u32 m = M[rnd() % 3]; u32 fn = F->addr, have;
    if (t < s->n) { P.what = 1; P.k = t; m &= s->w[t] == 1 ? 0xff : s->w[t] == 2 ? 0xffff : ~0u; struct need *d = need_of(fn); have = d && (int)d->n == s->n ? d->a[t] : 0; }
    else { P.what = 2; P.k = t - s->n; fn = C[P.k].fn; struct need *d = need_of(fn); if (!d) { P.what = 0; return; } have = d->ret; }
    if (!(m & ~have)) { P.what = 0; return; }
    P.x = rnd() & m; if (!P.x) P.x = m; int w = P.what, k = P.k, e = both(1); P.what = 0;
    if (e == E_DIFF || e == E_TRAP) { fprintf(g_probe, "%c %x %x %x %x\n", w == 1 ? 'A' : 'R', fn, w == 1 ? k : 0, m, F->addr); fflush(g_probe); struct need *d = need_of(fn); if (d) { if (w == 1) { if ((int)d->n == s->n) d->a[k] |= m; } else d->ret |= m; } }
}
static void test(void) {
    prepare(); nsoft = 0; static struct in co[512]; int nc = 0; rx = 88172645 ^ F->addr; int alias = 0, ok = 0, crash = 0, lng = 0, garb = 0, bad = 0, nk = 0, runs = 0, stale = 0; struct { struct diff d; int n; } kinds[12]; double t0 = now(), tc = t0; static char lf[1500]; int nleft = 1;
    if (g_one) { char *p = (char *)g_one; g_in.seed = strtoul(p, &p, 16); u32 g = strtoul(p, &p, 16); g_in.n = 0; while (*p) { while (*p == ' ') p++; if (!*p) break; struct ov *o = &g_in.o[g_in.n++]; o->key = strtoull(p, &p, 16); o->size = strtoul(p + 1, &p, 10); o->v = strtoul(p + 1, &p, 16); } g_say = 1 + g_v; int e = both(g); printf("%x: %d %s\n", F->addr, e, e ? D.kind : "same"); return; }
    printf("%08x ", F->addr); fflush(stdout);
    while (1) {
        double t = now(); if (t - t0 > g_secs) break;
        if (!(runs & 63)) { left(lf, sizeof lf, &nleft); if (done_ && ok >= g_runs && (!later || t - tc > g_secs / 8)) break; if (done_ && !later && t - t0 > g_secs / 2) break; if (!done_ && t - tc > g_secs / 2 && ok > g_runs && t - t0 > g_secs * .8) break; }
        struct in base; if (!nc || rnd() % 24 == 0) base = (struct in){ rnd(), 0 }; else base = co[rnd() & 1 ? rnd() % nc : nc - 1 - rnd() % (nc < 8 ? nc : 8)];
        static struct rl L0[1024]; int nL0 = 0; static typeof(W[0]) W0[128]; int nW0 = 0;
        for (int m = 0; m < 14; m++) {
            g_in = base; if (m) { memcpy(L, L0, nL0 * sizeof *L); nL = nL0; memcpy(W, W0, nW0 * sizeof *W); nW = nW0; for (int k = 1 + (rnd() % 3 == 0) + (rnd() % 9 == 0) * 3; k--;) change(&g_in); if (rnd() % 10 == 0) g_in.seed = rnd(); }
            struct in now_ = g_in; g_trap = 0; g_hit = npath = closer = 0; int e = both(1); if (e == E_OK) for (int q = 0; q < npath; q++) { u8 *z = &cov2[path[q] >> 1], w = 1 << (path[q] & 1); if (!(*z & w)) *z |= w, closer = 1; } runs++; static int shown; if (g_hit && shown < (getenv("SHOW") ? atoi(getenv("SHOW")) : 6)) { shown++; printf("    gets there, then %d %s\n", e, e ? g_why : ""); tell(&now_); }
            if (!m) { memcpy(L0, L, nL * sizeof *L); nL0 = nL; memcpy(W0, W, nW * sizeof *W); nW0 = nW; g_nopage = e == E_TRAP ? g_trap : 0; }
            static u32 sum; u32 s2 = ncov; if (s2 != sum || closer || !nc) { if (e == E_OK || e == E_DIFF || e == E_LONG || e == E_TRAP) { sum = s2; if (nc < 512) co[nc++] = now_; else co[rnd() % 512] = now_; tc = now(); } }
            if (e == E_SKIP) { printf("SKIP %s\n", g_why); return; }
            if (e == E_DIFF && overlap()) { alias++; continue; }
            sites(e); g_oonly = 0; if (e == E_OK) { ok++; if (g_probe) probe(); } else if (e == E_TRAP) crash++; else if (e == E_LONG) lng++;
            else {
                struct diff d = D; int k = 0, chg = g_chg; g_in = now_; int e2 = both(0x5555); struct diff x = D; g_in = now_; int same2 = e2 == E_DIFF && !strcmp(x.kind, d.kind) && x.site == d.site && x.i == d.i && x.vc == d.vc && x.vo == d.vo;
                if (!same2 && !(e2 == E_DIFF && (x.vo == d.vo) && x.vc != d.vc && !strcmp(x.kind, d.kind))) { garb++; continue; }
                if (!same2) strcat(d.kind, "*"); if (chg) strcat(d.kind, "~");
                bad++; while (k < nk && (strcmp(kinds[k].d.kind, d.kind) || kinds[k].d.site != d.site || kinds[k].d.i != d.i)) k++; if (k < nk) { kinds[k].n++; continue; } if (nk == 12) continue;
                kinds[nk].d = d; kinds[nk++].n = 1; if (nk > 1 && !g_v) continue; if (nk == 1) puts(""); printf("    %s at %x: call %d of %x, %d: original %x c %x (seed run)\n", d.kind, d.site, d.k, d.fn, d.i, d.vo, d.vc); tell(&now_);
            }
        }
    }
    left(lf, sizeof lf, &nleft);
    for (int i = 0; i < nCS; i++) if (!CS[i].ok && CS[i].no >= 8) printf("    NEVER PAST %x x%d\n", CS[i].at, CS[i].no);
    printf("%s%s ok %d crash %d long %d garbage %d alias %d bad %d left %d%s |", nk ? "  = " : "", nk ? "BAD" : ok < 50 ? "FEW" : done_ ? "GOOD" : "PART", ok, crash, lng, garb, alias, bad, nleft, nleft ? "" : ""); for (int i = 0; i < nk; i++) printf(" %s@%x x%d", kinds[i].d.kind, kinds[i].d.site, kinds[i].n); if (nsoft) printf(" | IN x%d %x at %x: %d original %x c %x", nsoft, soft.fn, soft.site, soft.i, soft.vo, soft.vc); printf(" |%s\n", lf);
    if (getenv("DEPTH")) for (int d = 0; d < nDP; d++) printf("DEPTH %08x at %x calls %x: original %x c %x\n", F->addr, DP[d].site, DP[d].fn, DP[d].o, DP[d].c);
}

/* follows every function's code from its start, tables of jumps too; prints whole block lists, better than the ones it got */
static void more_blocks(void) {
    static u32 st[1 << 16], tb[4096]; static u8 *seen, *lead, *ent; seen = calloc(1, TEXT + 64); lead = calloc(1, TEXT + 64); ent = calloc(1, TEXT + 64);
    for (int i = 0; i < nbl; i++) ent[bl[i][2] - IMG] = 1;
    for (int i = 0; i < nbl; i++) { u32 f = bl[i][2]; if (i && bl[i - 1][2] == f) continue; int n = 0, nt = 0, ch = 0; memset(seen, 0, TEXT); memset(lead, 0, TEXT); u32 hi = f;
        for (int k = i; k < nbl && bl[k][2] == f; k++) { st[n++] = bl[k][0]; lead[bl[k][0] - IMG] = 1; }
        while (n) { u32 p = st[--n]; lead[p - IMG] = 1; while (p >= IMG && p < IMG + TEXT - 16 && !seen[p - IMG]) {
            struct dins d; if (p != f && ent[p - IMG]) break; if (x86_decode(p, &d) || !d.len) break; for (int q = 0; q < d.len; q++) seen[p - IMG + q] = q ? 3 : 1; if (p > hi) hi = p; u32 nx = p + d.len;
            int j = d.op >= 0x70 && d.op <= 0x7f || d.op >= 0xe0 && d.op <= 0xe3 || d.op == 0x0f && d.op2 >= 0x80 && d.op2 <= 0x8f;
            if (j || d.op == 0xe9 || d.op == 0xeb) { u32 t = nx + (d.op == 0xe9 || d.op == 0x0f ? d.imm : (u32)(int8_t)d.imm); if (t >= IMG && t < IMG + TEXT && (!ent[t - IMG] || t == f) && n < 65000) { lead[t - IMG] = 1; if (!seen[t - IMG]) st[n++] = t; } if (!j) break; lead[nx - IMG] = 1; }
            if (d.op == 0xff && d.reg == 4) { u32 T = d.disp; if (d.mod != 3 && d.idx != 8 && T > f && T < IMG + TEXT) for (int q = 0; q < 1024; q++) { u32 v = *(u32 *)(img + (T + 4 * q - IMG)); if (v < f || v >= T || ent[v - IMG] && v != f || seen[T + 4 * q - IMG]) break; lead[v - IMG] = 1; if (!seen[v - IMG]) st[n++] = v; } break; }
            if (d.op == 0xff && d.reg == 5 || d.op == 0xc3 || d.op == 0xc2 || d.op == 0xcc) break;
            p = nx; } }
        for (u32 a = 0; a <= hi - IMG + 16; a++) if (seen[a] == 1 && lead[a]) { u32 e = a + 1; while (seen[e] && !(seen[e] == 1 && lead[e])) e++; printf("%08x %08x %08x\n", a + IMG, e + IMG, f); }
    }
}
int main(int n, char **a) { g_writes = !!getenv("W"); g_nochg = !!getenv("STILL"); g_wild = !!getenv("WILD"); if (getenv("AT")) g_at = strtoul(getenv("AT"), 0, 16);
    int i = 1; for (; i < n && a[i][0] == '-'; i++) { if (a[i][1] == 't') g_secs = atof(a[++i]); else if (a[i][1] == 'n') g_runs = atoi(a[++i]); else if (a[i][1] == 'v') g_v = 1; else if (a[i][1] == 'p') g_probe = fopen(a[++i], "a"); else if (a[i][1] == 'r') g_one = a[++i]; }
    long sz; u8 *b = slurp(a[i++], &sz); img = calloc(1, IMGEND - IMG + 65536); obj = calloc(1, OBJMAX); obj0 = calloc(1, OBJMAX); own = calloc(1, TEXT + 65536); cov = calloc(1, TEXT + 65536);
    if (b[0] == 'M') { u32 pe = *(u32 *)(b + 60), k = *(uint16_t *)(b + pe + 6), o = pe + 24 + *(uint16_t *)(b + pe + 20); for (u32 q = 0; q < k; q++) { u32 *s = (u32 *)(b + o + 40 * q + 8); u32 va = s[1] + 0x400000, m = s[2] < s[0] || !s[0] ? s[2] : s[0]; if (va >= IMG && va + m <= IMGEND) memcpy(img + (va - IMG), b + s[3], m); } }
    char *t = (char *)slurp(a[i++], &sz); bl = malloc(sizeof *bl * 200000); for (char *p = t; *p && nbl < 200000;) { for (int q = 0; q < 3; q++) bl[nbl][q] = strtoul(p, &p, 16); nbl++; while (*p && *p != '\n') p++; while (*p == '\n') p++; }
    bhead = calloc(TEXT, sizeof *bhead); bnext = calloc(nbl + 1, sizeof *bnext); for (int q = nbl; q--;) if (bl[q][2] - IMG < TEXT) { bnext[q + 1] = bhead[bl[q][2] - IMG]; bhead[bl[q][2] - IMG] = q + 1; }
    if (getenv("BLOCKS")) { more_blocks(); return 0; }
    if (getenv("CALLS")) {
        u8 *ent = calloc(1, TEXT + 64); for (int q = 0; q < nbl; q++) ent[bl[q][2] - IMG] = 1;
        for (int q = 0; q < nbl; q++) for (u32 p = bl[q][0]; p < bl[q][1];) { struct dins d; if (x86_decode(p, &d) || !d.len) break; u32 t2 = p + d.len + d.imm; if ((d.op == 0xe8 || d.op == 0xe9) && t2 - IMG < TEXT && ent[t2 - IMG]) printf("C %x %x\n", bl[q][2], t2); p += d.len; }
        for (u32 p = 0; p < IMGEND - IMG - 4; p++) { u32 v = *(u32 *)(img + p); if (v - IMG < TEXT && ent[v - IMG]) printf("M %x %x\n", p + IMG, v); } return 0; }
    t = (char *)slurp(a[i++], &sz); S = calloc(sizeof *S, 20000); for (char *p = strtok(t, "\n"); p; p = strtok(NULL, "\n")) { struct sig *s = &S[nS++]; int o; char w[64] = ""; sscanf(p, "%x %d %d %d %63s", &s->fn, &s->conv, &s->ret, &s->n, w); for (int q = 0; q < s->n && q < 24; q++) s->w[q] = w[q] - '0'; }
    char *only = getenv("ONLY") ? (char *)slurp(getenv("ONLY"), &sz) : NULL;
    if (getenv("NEEDS")) { FILE *f = fopen(getenv("NEEDS"), "r"); static char l[1000]; N = calloc(sizeof *N, 20000); while (f && fgets(l, sizeof l, f)) { char *p = l; struct need *d = &N[nN++]; d->fn = strtoul(p, &p, 16); d->ret = strtoul(p, &p, 16); d->n = strtoul(p, &p, 10); for (u32 q = 0; q < d->n && q < 24; q++) d->a[q] = strtoul(p, &p, 16); } if (f) fclose(f); }
    for (; i < n; i++) { if (!load(a[i])) { printf("%s: nothing in it\n", a[i]); continue; }
        if (getenv("SIGS")) { for (int q = 0; q < nhk; q++) { struct sig *s = &hk[q].s; printf("%x %d %d %d ", hk[q].addr, s->conv, s->ret, s->n); for (int w = 0; w < s->n; w++) printf("%d", s->w[w]); puts(s->n ? "" : "-"); } continue; } for (int q = 0; q < nhk; q++) { if (only) { char t[16]; snprintf(t, 16, " %x ", hk[q].addr); if (!strstr(only, t)) continue; } fflush(stdout); pid_t p = fork(); if (!p) { F = &hk[q]; test(); fflush(stdout); _exit(0); } int st; waitpid(p, &st, 0); if (st) printf("  died %x\n", st); } }
    return 0;
}
