/* i386 interpreter for the game's original code: integer ISA, MMX and x87. The web build runs the
 * game on it; natively YGO_INTERP=1 does the same, so its traces can be checked against the CPU.
 * Guest addresses are host addresses (both are 32-bit), so memory access is a plain load/store. */
#define _GNU_SOURCE
#include "win.h"
#include <math.h>
#include <pthread.h>
#define HOT static inline __attribute__((always_inline))

int g_interp;

enum { EAX, ECX, EDX, EBX, ESP, EBP, ESI, EDI };
enum { CF = 0x1, PF = 0x4, AF = 0x10, ZF = 0x40, SF = 0x80, DF = 0x400, OF = 0x800 };
#define ARITH (CF | PF | AF | ZF | SF | OF)
enum { L_NONE, L_ADD, L_ADC, L_SUB, L_SBB, L_LOGIC, L_INC, L_DEC };

struct cpu {
    uint32_t r[8];
    uint32_t eip;
    uint32_t fl;                    /* eflags; the arithmetic bits are stale while lop != L_NONE */
    uint32_t la, lb, lr;            /* lazy flags: operands and result, masked to lsz */
    uint8_t lop, lsz, lcf;
    uint32_t fs;
    uint32_t ieip;                  /* address of the instruction being executed */
    double st[8]; int top; uint8_t tag[8];   /* tag: 1 = empty */
    uint16_t fcw, fsw;
    uint64_t mm[8];
};
static _Thread_local struct cpu *t_cpu;

/* ---------------- memory ---------------- */
#define PTR(a) ((uint8_t *)(uintptr_t)(a))
static inline uint8_t rd8(uint32_t a) { return *PTR(a); }
static inline uint16_t rd16(uint32_t a) { uint16_t v; memcpy(&v, PTR(a), 2); return v; }
static inline uint32_t rd32(uint32_t a) { uint32_t v; memcpy(&v, PTR(a), 4); return v; }
static inline uint64_t rd64(uint32_t a) { uint64_t v; memcpy(&v, PTR(a), 8); return v; }
static inline void wr8(uint32_t a, uint8_t v) { *PTR(a) = v; }
static inline void wr16(uint32_t a, uint16_t v) { memcpy(PTR(a), &v, 2); }
static inline void wr32(uint32_t a, uint32_t v) { memcpy(PTR(a), &v, 4); }
static inline void wr64(uint32_t a, uint64_t v) { memcpy(PTR(a), &v, 8); }
static inline uint32_t rdsz(uint32_t a, int sz) { return sz == 4 ? rd32(a) : sz == 2 ? rd16(a) : rd8(a); }
static inline void wrsz(uint32_t a, uint32_t v, int sz) { if (sz == 4) wr32(a, v); else if (sz == 2) wr16(a, v); else wr8(a, v); }
static inline uint32_t mask(int sz) { return sz == 4 ? 0xffffffffu : sz == 2 ? 0xffff : 0xff; }
static inline uint32_t topbit(int sz) { return sz == 4 ? 0x80000000u : sz == 2 ? 0x8000 : 0x80; }
static inline int32_t sext(uint32_t v, int sz) { return sz == 4 ? (int32_t)v : sz == 2 ? (int16_t)v : (int8_t)v; }

static inline void push(struct cpu *c, uint32_t v) { c->r[ESP] -= 4; wr32(c->r[ESP], v); }
static inline uint32_t pop(struct cpu *c) { uint32_t v = rd32(c->r[ESP]); c->r[ESP] += 4; return v; }

HOT uint32_t getr(struct cpu *c, int i, int sz) {
    if (sz == 4) return c->r[i];
    if (sz == 2) return c->r[i] & 0xffff;
    return i < 4 ? c->r[i] & 0xff : (c->r[i - 4] >> 8) & 0xff;
}
HOT void setr(struct cpu *c, int i, uint32_t v, int sz) {
    if (sz == 4) c->r[i] = v;
    else if (sz == 2) c->r[i] = (c->r[i] & 0xffff0000) | (v & 0xffff);
    else if (i < 4) c->r[i] = (c->r[i] & 0xffffff00) | (v & 0xff);
    else c->r[i - 4] = (c->r[i - 4] & 0xffff00ff) | ((v & 0xff) << 8);
}

/* ---------------- flags ---------------- */
static inline int parity(uint32_t v) { return !__builtin_parity(v & 0xff); }
static uint32_t flags(struct cpu *c) {
    if (c->lop == L_NONE) return c->fl;
    uint32_t sb = topbit(c->lsz), a = c->la, b = c->lb, r = c->lr, cf = 0, of = 0, af = 0;
    switch (c->lop) {
    case L_ADD: cf = r < a; of = ((a ^ r) & (b ^ r) & sb) != 0; af = (a ^ b ^ r) & 0x10; break;
    case L_ADC: cf = c->lcf ? r <= a : r < a; of = ((a ^ r) & (b ^ r) & sb) != 0; af = (a ^ b ^ r) & 0x10; break;
    case L_SUB: cf = a < b; of = ((a ^ b) & (a ^ r) & sb) != 0; af = (a ^ b ^ r) & 0x10; break;
    case L_SBB: cf = c->lcf ? a <= b : a < b; of = ((a ^ b) & (a ^ r) & sb) != 0; af = (a ^ b ^ r) & 0x10; break;
    case L_LOGIC: break;
    case L_INC: cf = c->lcf; of = r == sb; af = (r & 0xf) == 0; break;
    case L_DEC: cf = c->lcf; of = r == sb - 1; af = (r & 0xf) == 0xf; break;
    }
    uint32_t f = c->fl & ~ARITH;
    if (cf) f |= CF;
    if (parity(r)) f |= PF;
    if (af) f |= AF;
    if (!r) f |= ZF;
    if (r & sb) f |= SF;
    if (of) f |= OF;
    c->fl = f; c->lop = L_NONE;
    return f;
}
static inline int getcf(struct cpu *c) {
    switch (c->lop) {
    case L_NONE: return c->fl & CF;
    case L_ADD: return c->lr < c->la;
    case L_SUB: return c->la < c->lb;
    case L_LOGIC: return 0;
    default: return flags(c) & CF;
    }
}
HOT void setlazy(struct cpu *c, int op, uint32_t a, uint32_t b, uint32_t r, int sz) {
    uint32_t m = mask(sz);
    c->lop = op; c->lsz = sz; c->la = a & m; c->lb = b & m; c->lr = r & m;
}
HOT int cond(struct cpu *c, int cc) {
    int r;
    if (c->lop == L_SUB) {
        uint32_t a = c->la, b = c->lb;
        switch (cc >> 1) {
        case 1: r = a < b; return r ^ (cc & 1);
        case 2: r = a == b; return r ^ (cc & 1);
        case 3: r = a <= b; return r ^ (cc & 1);
        case 6: r = sext(a, c->lsz) < sext(b, c->lsz); return r ^ (cc & 1);
        case 7: r = sext(a, c->lsz) <= sext(b, c->lsz); return r ^ (cc & 1);
        }
    } else if (c->lop == L_LOGIC) {
        uint32_t v = c->lr, sb = topbit(c->lsz);
        switch (cc >> 1) {
        case 0: case 1: r = 0; return r ^ (cc & 1);
        case 2: r = v == 0; return r ^ (cc & 1);
        case 3: r = v == 0; return r ^ (cc & 1);
        case 4: case 6: r = (v & sb) != 0; return r ^ (cc & 1);
        case 7: r = v == 0 || (v & sb); return r ^ (cc & 1);
        }
    }
    uint32_t f = flags(c);
    switch (cc >> 1) {
    case 0: r = (f & OF) != 0; break;
    case 1: r = (f & CF) != 0; break;
    case 2: r = (f & ZF) != 0; break;
    case 3: r = (f & (CF | ZF)) != 0; break;
    case 4: r = (f & SF) != 0; break;
    case 5: r = (f & PF) != 0; break;
    case 6: r = !(f & SF) != !(f & OF); break;
    default: r = (f & ZF) || (!(f & SF) != !(f & OF)); break;
    }
    return r ^ (cc & 1);
}

HOT uint32_t alu(struct cpu *c, int op, uint32_t a, uint32_t b, int sz) {
    uint32_t r, cf;
    switch (op) {
    case 0: r = a + b; setlazy(c, L_ADD, a, b, r, sz); break;
    case 1: r = a | b; setlazy(c, L_LOGIC, a, b, r, sz); break;
    case 2: cf = getcf(c); r = a + b + cf; setlazy(c, L_ADC, a, b, r, sz); c->lcf = cf; break;
    case 3: cf = getcf(c); r = a - b - cf; setlazy(c, L_SBB, a, b, r, sz); c->lcf = cf; break;
    case 4: r = a & b; setlazy(c, L_LOGIC, a, b, r, sz); break;
    case 6: r = a ^ b; setlazy(c, L_LOGIC, a, b, r, sz); break;
    default: r = a - b; setlazy(c, L_SUB, a, b, r, sz); break;
    }
    return r & mask(sz);
}
HOT uint32_t incdec(struct cpu *c, uint32_t a, int dec, int sz) {
    uint8_t cf = getcf(c);
    uint32_t r = dec ? a - 1 : a + 1;
    setlazy(c, dec ? L_DEC : L_INC, a, 1, r, sz); c->lcf = cf;
    return r & mask(sz);
}
static void setfl(struct cpu *c, uint32_t r, int sz, int cf, int of) {
    uint32_t f = flags(c) & ~ARITH;
    r &= mask(sz);
    if (cf) f |= CF;
    if (parity(r)) f |= PF;
    if (!r) f |= ZF;
    if (r & topbit(sz)) f |= SF;
    if (of) f |= OF;
    c->fl = f;
}
static uint32_t shift(struct cpu *c, int op, uint32_t v, unsigned cnt, int sz) {
    int bits = sz * 8;
    uint32_t m = mask(sz), sb = topbit(sz), r;
    cnt &= 31;
    if (!cnt) return v;
    v &= m;
    uint32_t f = flags(c);
    int cf, of;
    switch (op) {
    case 0: { unsigned n = cnt % bits; r = n ? ((v << n) | (v >> (bits - n))) & m : v;
              cf = r & 1; of = ((r & sb) != 0) ^ cf;
              c->fl = (f & ~(CF | OF)) | (cf ? CF : 0) | (of ? OF : 0); return r; }
    case 1: { unsigned n = cnt % bits; r = n ? ((v >> n) | (v << (bits - n))) & m : v;
              cf = (r & sb) != 0; of = cf ^ ((r & (sb >> 1)) != 0);
              c->fl = (f & ~(CF | OF)) | (cf ? CF : 0) | (of ? OF : 0); return r; }
    case 2: { unsigned n = cnt % (bits + 1); uint64_t x = ((uint64_t)(f & CF) << bits) | v;
              for (unsigned i = 0; i < n; i++) x = ((x << 1) | (x >> bits)) & ((2ull << bits) - 1);
              r = x & m; cf = (x >> bits) & 1; of = ((r & sb) != 0) ^ cf;
              c->fl = (f & ~(CF | OF)) | (cf ? CF : 0) | (of ? OF : 0); return r; }
    case 3: { unsigned n = cnt % (bits + 1); uint64_t x = ((uint64_t)(f & CF) << bits) | v;
              of = ((v & sb) != 0) ^ (f & CF);
              for (unsigned i = 0; i < n; i++) x = ((x >> 1) | ((x & 1) << bits)) & ((2ull << bits) - 1);
              r = x & m; cf = (x >> bits) & 1;
              c->fl = (f & ~(CF | OF)) | (cf ? CF : 0) | (of ? OF : 0); return r; }
    case 4: case 6:
        r = cnt < 32 ? (v << cnt) & m : 0;
        cf = cnt <= (unsigned)bits ? (v >> (bits - cnt)) & 1 : 0;
        of = ((r & sb) != 0) ^ cf;
        setfl(c, r, sz, cf, of); c->fl &= ~AF; return r;
    case 5:
        r = v >> cnt;
        cf = (v >> (cnt - 1)) & 1;
        of = (v & sb) != 0;
        setfl(c, r, sz, cf, of); c->fl &= ~AF; return r;
    default: {
        int32_t s = sext(v, sz);
        r = (uint32_t)(s >> (cnt > 31 ? 31 : cnt)) & m;
        cf = (s >> (cnt - 1 > 31 ? 31 : cnt - 1)) & 1;
        setfl(c, r, sz, cf, 0); c->fl &= ~AF; return r; }
    }
}

/* ---------------- decoding ----------------
 * Each instruction is decoded once into a dins (prefixes, ModRM fields, address recipe, immediates)
 * and cached by address; executing it then needs no byte parsing. Game code never changes after
 * startup, so the cache is never invalidated. */
struct dins {
    uint8_t len, op, op2, osz, rep, fs, mod, reg, rm, base, idx, scale;
    uint32_t disp, imm, imm2;
};
struct modrm { int mod, reg, rm; uint32_t a; };
HOT void decode_modrm(struct cpu *c, const struct dins *d, struct modrm *m) {
    m->mod = d->mod; m->reg = d->reg; m->rm = d->rm;
    if (d->mod == 3) return;
    uint32_t a = d->disp;
    if (d->base != 8) a += c->r[d->base];
    if (d->idx != 8) a += c->r[d->idx] << d->scale;
    m->a = d->fs ? a + c->fs : a;
}
HOT uint32_t rm_get(struct cpu *c, struct modrm *m, int sz) { return m->mod == 3 ? getr(c, m->rm, sz) : rdsz(m->a, sz); }
HOT void rm_set(struct cpu *c, struct modrm *m, uint32_t v, int sz) { if (m->mod == 3) setr(c, m->rm, v, sz); else wrsz(m->a, v, sz); }
/* Hot inner loops of game functions not decompiled yet, run natively under the interpreter. Each one
 * must leave registers, memory and flags exactly as the original loop does, and set eip to its exit. */
static void loop_4adb27(struct cpu *c) {      /* blitter row copy, 16 bytes per pass */
    uint32_t s = c->r[EAX], d = c->r[ECX], n = c->r[ESI], v = c->r[EDX];
    do { for (int i = 0; i < 16; i += 4) { v = rd32(s + i); wr32(d + i, v); } s += 16; d += 16; } while (--n);
    c->r[EAX] = s; c->r[ECX] = d; c->r[ESI] = 0; c->r[EDX] = v;
    setlazy(c, L_DEC, 1, 1, 0, 4); c->lcf = d < 16;
    c->eip = 0x4adb46;
}
/* 8 calls per pass to Pixel16_Blend (0x4cbde0); only with that function decompiled, since the
 * register state left behind is the one after a host call */
static void (__attribute__((thiscall)) *g_blend16)(uint32_t dst, uint32_t src);
static void loop_4cb904(struct cpu *c) {
    uint32_t sp = c->r[ESP], n = rd32(sp + 0x14), dst = c->r[EBP], src = c->r[EBX];
    do { for (int k = 0; k < 8; k++) g_blend16(dst + 2 * k, src + 4 * k); dst += 16; src += 32; } while (--n);
    wr32(sp - 4, src - 32 + 0x1c); wr32(sp - 8, 0x4cb95c);
    wr32(sp + 0x14, 0);
    c->r[EBP] = dst; c->r[ESI] = dst + 4; c->r[EBX] = src; c->r[EDI] = src + 8;
    c->r[EAX] = c->r[ECX] = c->r[EDX] = 0;
    setlazy(c, L_DEC, 1, 1, 0, 4); c->lcf = src + 8 < 0x20;
    c->eip = 0x4cb973;
}
static const struct { uint32_t at; void (*fn)(struct cpu *); } g_loops[] = {
    { 0x4adb27, loop_4adb27 },
    { 0x4cb904, loop_4cb904 },
};

static int decode(uint32_t eip, struct dins *d) {
    const uint8_t *p0 = PTR(eip), *p = p0;
    memset(d, 0, sizeof *d);
    d->osz = 4; d->base = d->idx = 8; d->mod = 0xff;
    for (;; p++) {
        switch (*p) {
        case 0x66: d->osz = 2; continue;
        case 0xf2: d->rep = 2; continue;
        case 0xf3: d->rep = 3; continue;
        case 0x64: d->fs = 1; continue;
        case 0xf0: case 0x26: case 0x2e: case 0x36: case 0x3e: continue;
        case 0x65: case 0x67: return -1;
        }
        break;
    }
    for (unsigned i = 0; i < sizeof g_loops / sizeof *g_loops; i++)
        if (g_loops[i].at == eip && (g_loops[i].fn != loop_4cb904 || (g_blend16 = hook_fn(0x4cbde0)))) { d->op = 0xf1; d->imm = i; return 0; }
    uint8_t op = *p++;
    int modrm = 0, isz = 0, isz2 = 0;
    d->op = op;
    if (op == 0x0f) {
        uint8_t o = *p++; d->op2 = o;
        if (o == 0x0b || (o >= 0x80 && o <= 0x8f)) isz = 4;
        else if (!(o == 0x31 || o == 0xa2 || o == 0x77 || (o >= 0xc8 && o <= 0xcf))) {
            modrm = 1;
            if ((o >= 0x70 && o <= 0x73) || o == 0xa4 || o == 0xac || o == 0xba) isz = 1;
        }
    } else if (op < 0x40 && (op & 7) < 6) {
        if ((op & 7) < 4) modrm = 1; else isz = (op & 7) == 4 ? 1 : d->osz;
    } else switch (op) {
    case 0x62: case 0x63: case 0x84 ... 0x8f: case 0xc4: case 0xc5: case 0xd0 ... 0xd3: case 0xd8 ... 0xdf:
    case 0xf6: case 0xf7: case 0xfe: case 0xff: modrm = 1; break;
    case 0x69: case 0x81: case 0xc7: modrm = 1; isz = d->osz; break;
    case 0x6b: case 0x80: case 0x82: case 0x83: case 0xc0: case 0xc1: case 0xc6: modrm = 1; isz = 1; break;
    case 0x68: case 0xa9: case 0xb8 ... 0xbf: isz = d->osz; break;
    case 0x6a: case 0x70 ... 0x7f: case 0xa8: case 0xb0 ... 0xb7: case 0xcd: case 0xd4: case 0xd5:
    case 0xe0 ... 0xe7: case 0xeb: isz = 1; break;
    case 0xa0 ... 0xa3: case 0xe8: case 0xe9: isz = 4; break;
    case 0xc2: case 0xca: isz = 2; break;
    case 0xc8: isz = 2; isz2 = 1; break;
    case 0x9a: case 0xea: isz = 6; break;
    }
    if (modrm) {
        uint8_t b = *p++;
        d->mod = b >> 6; d->reg = (b >> 3) & 7; d->rm = b & 7;
        if (d->mod != 3) {
            if (d->rm == 4) {
                uint8_t sib = *p++;
                d->idx = ((sib >> 3) & 7) == 4 ? 8 : (sib >> 3) & 7; d->scale = sib >> 6;
                if ((sib & 7) == 5 && d->mod == 0) { d->disp = rd32((uint32_t)(uintptr_t)p); p += 4; }
                else d->base = sib & 7;
            } else if (d->rm == 5 && d->mod == 0) { d->disp = rd32((uint32_t)(uintptr_t)p); p += 4; }
            else d->base = d->rm;
            if (d->mod == 1) d->disp += (uint32_t)(int8_t)*p++;
            else if (d->mod == 2) { d->disp += rd32((uint32_t)(uintptr_t)p); p += 4; }
        }
        if ((op == 0xf6 || op == 0xf7) && d->reg < 2) isz = op == 0xf6 ? 1 : d->osz;
    }
    if (isz == 6) return -1;
    if (isz) { d->imm = isz == 4 ? rd32((uint32_t)(uintptr_t)p) : isz == 2 ? rd16((uint32_t)(uintptr_t)p) : *p; p += isz; }
    if (isz2) { d->imm2 = *p; p += isz2; }
    d->len = p - p0;
    return 0;
}

/* the cache: one pointer per byte of the code section and of the thunk region */
#define TEXT_LO 0x401000u
#define TEXT_HI 0x5da000u
static struct dins **g_dtext, **g_dthunk;
static struct dins *g_dpool; static int g_dpool_left;
static pthread_mutex_t g_dlock = PTHREAD_MUTEX_INITIALIZER;
static _Noreturn void bad_at(uint32_t eip, const char *what);
static __attribute__((noinline)) const struct dins *decode_miss(uint32_t eip) {
    struct dins **slot = eip - TEXT_LO < TEXT_HI - TEXT_LO ? &g_dtext[eip - TEXT_LO]
                       : eip - THUNK_BASE < THUNK_MAX * THUNK_SIZE ? &g_dthunk[eip - THUNK_BASE] : NULL;
    if (!slot) bad_at(eip, "executing outside the game code");
    struct dins d;
    if (decode(eip, &d)) bad_at(eip, "undecodable instruction");
    pthread_mutex_lock(&g_dlock);
    if (!*slot) {
        if (!g_dpool_left) { g_dpool = (calloc)(4096, sizeof *g_dpool); g_dpool_left = 4096; }
        struct dins *n = g_dpool++; g_dpool_left--;
        *n = d;
        __atomic_store_n(slot, n, __ATOMIC_RELEASE);
    }
    pthread_mutex_unlock(&g_dlock);
    return *slot;
}
HOT const struct dins *fetch(uint32_t eip) {
    struct dins *d = NULL;
    if (eip - TEXT_LO < TEXT_HI - TEXT_LO) d = __atomic_load_n(&g_dtext[eip - TEXT_LO], __ATOMIC_ACQUIRE);
    else if (eip - THUNK_BASE < THUNK_MAX * THUNK_SIZE) d = __atomic_load_n(&g_dthunk[eip - THUNK_BASE], __ATOMIC_ACQUIRE);
    return d ? d : decode_miss(eip);
}

static _Noreturn void bad_at(uint32_t eip, const char *what) {
    uint8_t *p = PTR(eip);
    yfatal("interpreter: %s at %08x: %02x %02x %02x %02x %02x %02x", what, eip, p[0], p[1], p[2], p[3], p[4], p[5]);
}
static _Noreturn void bad(struct cpu *c, const char *what) { bad_at(c->ieip, what); }

/* ---------------- x87 ---------------- */
#define ST(i) c->st[(c->top + (i)) & 7]
enum { C0 = 0x100, C1 = 0x200, C2 = 0x400, C3 = 0x4000 };
static inline double fround(struct cpu *c, double v) { return ((c->fcw >> 8) & 3) == 0 ? (double)(float)v : v; }
static inline void fpush(struct cpu *c, double v) { c->top = (c->top - 1) & 7; c->st[c->top] = v; c->tag[c->top] = 0; }
static inline void fpop(struct cpu *c) { c->tag[c->top] = 1; c->top = (c->top + 1) & 7; }
static void fcompare(struct cpu *c, double a, double b) {
    c->fsw &= ~(C0 | C2 | C3);
    if (isnan(a) || isnan(b)) c->fsw |= C0 | C2 | C3;
    else if (a < b) c->fsw |= C0;
    else if (a == b) c->fsw |= C3;
}
static void fcomi(struct cpu *c, double a, double b) {
    uint32_t f = flags(c) & ~(ZF | PF | CF | OF | SF | AF);
    if (isnan(a) || isnan(b)) f |= ZF | PF | CF;
    else if (a < b) f |= CF;
    else if (a == b) f |= ZF;
    c->fl = f;
}
static double frnd(struct cpu *c, double v) {
    switch ((c->fcw >> 10) & 3) {
    case 0: return nearbyint(v);
    case 1: return floor(v);
    case 2: return ceil(v);
    default: return trunc(v);
    }
}
static int64_t fint(struct cpu *c, double v, int bits) {
    double r = frnd(c, v);
    double lim = bits == 64 ? 9223372036854775808.0 : bits == 32 ? 2147483648.0 : 32768.0;
    if (!(r >= -lim && r < lim)) return bits == 64 ? INT64_MIN : bits == 32 ? INT32_MIN : INT16_MIN;
    return (int64_t)r;
}
static double arith(int op, double a, double b) {   /* D8 /op order: add mul com comp sub subr div divr */
    switch (op) {
    case 0: return a + b;
    case 1: return a * b;
    case 4: return a - b;
    case 5: return b - a;
    case 6: return a / b;
    default: return b / a;
    }
}
static double ld80(uint32_t a) {
    uint64_t m = rd64(a); uint16_t se = rd16(a + 8);
    int e = se & 0x7fff; double v;
    if (!e && !m) v = 0;
    else if (e == 0x7fff) v = (m << 1) ? NAN : INFINITY;
    else v = ldexp((double)m, e - 16383 - 63);
    return se & 0x8000 ? -v : v;
}
static void st80(uint32_t a, double v) {
    uint16_t se = topbit(v) ? 0x8000 : 0; uint64_t m = 0;
    if (isnan(v)) { se |= 0x7fff; m = 0xc000000000000000ull; }
    else if (isinf(v)) { se |= 0x7fff; m = 0x8000000000000000ull; }
    else if (v != 0) { int e; double f = frexp(fabs(v), &e); m = (uint64_t)ldexp(f, 64); se |= (uint16_t)(e - 1 + 16383); }
    wr64(a, m); wr16(a + 8, se);
}
static uint16_t ftagword(struct cpu *c) {
    uint16_t t = 0;
    for (int i = 0; i < 8; i++) {
        int k = c->tag[i] ? 3 : c->st[i] == 0 ? 1 : isfinite(c->st[i]) ? 0 : 2;
        t |= k << (2 * i);
    }
    return t;
}
static inline uint16_t fstatus(struct cpu *c) { return (c->fsw & ~0x3800) | ((c->top & 7) << 11); }

static void x87(struct cpu *c, const struct dins *d, uint8_t op) {
    struct modrm m; decode_modrm(c, d, &m);
    int r = m.reg;
    if (m.mod != 3) {
        uint32_t a = m.a;
        switch (op) {
        case 0xd8: case 0xdc: case 0xda: case 0xde: {
            double v = op == 0xd8 ? (double)({ float f; uint32_t x = rd32(a); memcpy(&f, &x, 4); f; })
                     : op == 0xdc ? ({ double d; uint64_t x = rd64(a); memcpy(&d, &x, 8); d; })
                     : op == 0xda ? (double)(int32_t)rd32(a) : (double)(int16_t)rd16(a);
            if (r == 2 || r == 3) { fcompare(c, ST(0), v); if (r == 3) fpop(c); }
            else ST(0) = fround(c, arith(r, ST(0), v));
            return;
        }
        case 0xd9:
            switch (r) {
            case 0: { float f; uint32_t x = rd32(a); memcpy(&f, &x, 4); fpush(c, f); return; }
            case 2: case 3: { float f = (float)ST(0); uint32_t x; memcpy(&x, &f, 4); wr32(a, x); if (r == 3) fpop(c); return; }
            case 4: c->fcw = rd16(a); c->fsw = rd16(a + 4); c->top = (c->fsw >> 11) & 7;
                    for (int i = 0; i < 8; i++) c->tag[i] = ((rd16(a + 8) >> (2 * i)) & 3) == 3; return;
            case 5: c->fcw = rd16(a); return;
            case 6: wr32(a, c->fcw | 0xffff0000); wr32(a + 4, fstatus(c) | 0xffff0000); wr32(a + 8, ftagword(c) | 0xffff0000);
                    for (int i = 12; i < 28; i += 4) wr32(a + i, 0); return;
            case 7: wr16(a, c->fcw); return;
            }
            break;
        case 0xdb:
            switch (r) {
            case 0: fpush(c, (int32_t)rd32(a)); return;
            case 1: wr32(a, (uint32_t)(int32_t)fint(&(struct cpu){ .fcw = 0xc00 }, ST(0), 32)); fpop(c); return;
            case 2: case 3: wr32(a, (uint32_t)(int32_t)fint(c, ST(0), 32)); if (r == 3) fpop(c); return;
            case 5: fpush(c, ld80(a)); return;
            case 7: st80(a, ST(0)); fpop(c); return;
            }
            break;
        case 0xdd:
            switch (r) {
            case 0: { double d; uint64_t x = rd64(a); memcpy(&d, &x, 8); fpush(c, d); return; }
            case 1: wr64(a, (uint64_t)fint(&(struct cpu){ .fcw = 0xc00 }, ST(0), 64)); fpop(c); return;
            case 2: case 3: { double d = ST(0); uint64_t x; memcpy(&x, &d, 8); wr64(a, x); if (r == 3) fpop(c); return; }
            case 4: c->fcw = rd16(a); c->fsw = rd16(a + 4); c->top = (c->fsw >> 11) & 7;
                    for (int i = 0; i < 8; i++) { c->tag[i] = ((rd16(a + 8) >> (2 * i)) & 3) == 3; c->st[(c->top + i) & 7] = ld80(a + 28 + 10 * i); }
                    return;
            case 6: wr32(a, c->fcw | 0xffff0000); wr32(a + 4, fstatus(c) | 0xffff0000); wr32(a + 8, ftagword(c) | 0xffff0000);
                    for (int i = 12; i < 28; i += 4) wr32(a + i, 0);
                    for (int i = 0; i < 8; i++) st80(a + 28 + 10 * i, ST(i));
                    c->fcw = 0x37f; c->fsw = 0; c->top = 0; memset(c->tag, 1, 8); return;
            case 7: wr16(a, fstatus(c)); return;
            }
            break;
        case 0xdf:
            switch (r) {
            case 0: fpush(c, (int16_t)rd16(a)); return;
            case 1: wr16(a, (uint16_t)fint(&(struct cpu){ .fcw = 0xc00 }, ST(0), 16)); fpop(c); return;
            case 2: case 3: wr16(a, (uint16_t)fint(c, ST(0), 16)); if (r == 3) fpop(c); return;
            case 5: fpush(c, (double)(int64_t)rd64(a)); return;
            case 7: wr64(a, (uint64_t)fint(c, ST(0), 64)); fpop(c); return;
            }
            break;
        }
        bad(c, "x87 memory op");
    }
    int i = m.rm;
    switch (op) {
    case 0xd8:
        if (r == 2 || r == 3) { fcompare(c, ST(0), ST(i)); if (r == 3) fpop(c); }
        else ST(0) = fround(c, arith(r, ST(0), ST(i)));
        return;
    case 0xdc: case 0xde:
        if (op == 0xde && r == 3 && i == 1) { fcompare(c, ST(0), ST(1)); fpop(c); fpop(c); return; }   /* fcompp */
        if (r == 2 || r == 3) { fcompare(c, ST(0), ST(i)); if (r == 3) fpop(c); return; }
        /* reg forms: st(i) = st(i) op st(0), with sub/subr and div/divr swapped vs D8 */
        switch (r) {
        case 0: ST(i) = fround(c, ST(i) + ST(0)); break;
        case 1: ST(i) = fround(c, ST(i) * ST(0)); break;
        case 4: ST(i) = fround(c, ST(0) - ST(i)); break;
        case 5: ST(i) = fround(c, ST(i) - ST(0)); break;
        case 6: ST(i) = fround(c, ST(0) / ST(i)); break;
        case 7: ST(i) = fround(c, ST(i) / ST(0)); break;
        }
        if (op == 0xde) fpop(c);
        return;
    case 0xd9:
        switch (r) {
        case 0: { double v = ST(i); fpush(c, v); return; }
        case 1: { double t = ST(0); ST(0) = ST(i); ST(i) = t; return; }
        case 2: return;   /* fnop */
        case 3: ST(i) = ST(0); fpop(c); return;
        }
        switch (m.rm | (r << 3)) {
        case 0x20: ST(0) = -ST(0); return;
        case 0x21: ST(0) = fabs(ST(0)); return;
        case 0x24: fcompare(c, ST(0), 0.0); return;
        case 0x25: {
            double v = ST(0); c->fsw &= ~(C0 | C1 | C2 | C3);
            if (topbit(v)) c->fsw |= C1;
            if (c->tag[c->top]) c->fsw |= C3 | C0;
            else if (isnan(v)) c->fsw |= C0;
            else if (isinf(v)) c->fsw |= C2 | C0;
            else if (v == 0) c->fsw |= C3;
            else if (fpclassify(v) == FP_SUBNORMAL) c->fsw |= C3 | C2;
            else c->fsw |= C2;
            return;
        }
        case 0x28: fpush(c, 1.0); return;
        case 0x29: fpush(c, 3.321928094887362347870319429489390175864831393); return;
        case 0x2a: fpush(c, 1.442695040888963407359924681001892137426645954); return;
        case 0x2b: fpush(c, M_PI); return;
        case 0x2c: fpush(c, 0.301029995663981195213738894724493026768189881); return;
        case 0x2d: fpush(c, M_LN2); return;
        case 0x2e: fpush(c, 0.0); return;
        case 0x30: ST(0) = fround(c, exp2(ST(0)) - 1); return;
        case 0x31: ST(1) = fround(c, ST(1) * log2(ST(0))); fpop(c); return;
        case 0x32: ST(0) = fround(c, tan(ST(0))); fpush(c, 1.0); c->fsw &= ~C2; return;
        case 0x33: ST(1) = fround(c, atan2(ST(1), ST(0))); fpop(c); return;
        case 0x34: { int e; double f = frexp(ST(0), &e); ST(0) = e - 1; fpush(c, f * 2); return; }
        case 0x35: ST(0) = remainder(ST(0), ST(1)); c->fsw &= ~C2; return;
        case 0x36: c->top = (c->top - 1) & 7; return;
        case 0x37: c->top = (c->top + 1) & 7; return;
        case 0x38: ST(0) = fmod(ST(0), ST(1)); c->fsw &= ~C2; return;
        case 0x39: ST(1) = fround(c, ST(1) * log2(ST(0) + 1)); fpop(c); return;
        case 0x3a: ST(0) = fround(c, sqrt(ST(0))); return;
        case 0x3b: { double v = ST(0); ST(0) = fround(c, sin(v)); fpush(c, fround(c, cos(v))); c->fsw &= ~C2; return; }
        case 0x3c: ST(0) = frnd(c, ST(0)); return;
        case 0x3d: ST(0) = fround(c, ldexp(ST(0), (int)trunc(ST(1)))); return;
        case 0x3e: ST(0) = fround(c, sin(ST(0))); c->fsw &= ~C2; return;
        case 0x3f: ST(0) = fround(c, cos(ST(0))); c->fsw &= ~C2; return;
        }
        break;
    case 0xda:
        if (r == 5 && i == 1) { fcompare(c, ST(0), ST(1)); fpop(c); fpop(c); return; }   /* fucompp */
        if (r < 4) { static const int cc[4] = { 2, 4, 6, 10 }; if (cond(c, cc[r])) ST(0) = ST(i); return; }
        break;
    case 0xdb:
        if (r < 4) { static const int cc[4] = { 3, 5, 7, 11 }; if (cond(c, cc[r])) ST(0) = ST(i); return; }
        if (r == 4 && i == 2) { c->fsw &= 0x7f00; return; }                        /* fnclex */
        if (r == 4 && i == 3) { c->fcw = 0x37f; c->fsw = 0; c->top = 0; memset(c->tag, 1, 8); return; }   /* fninit */
        if (r == 5 || r == 6) { fcomi(c, ST(0), ST(i)); return; }
        break;
    case 0xdd:
        switch (r) {
        case 0: c->tag[(c->top + i) & 7] = 1; return;
        case 2: ST(i) = ST(0); return;
        case 3: ST(i) = ST(0); fpop(c); return;
        case 4: fcompare(c, ST(0), ST(i)); return;
        case 5: fcompare(c, ST(0), ST(i)); fpop(c); return;
        }
        break;
    case 0xdf:
        if (r == 4 && i == 0) { setr(c, EAX, fstatus(c), 2); return; }
        if (r == 5 || r == 6) { fcomi(c, ST(0), ST(i)); fpop(c); return; }
        break;
    }
    bad(c, "x87 op");
}

/* ---------------- MMX ---------------- */
#define LANES(T, n, expr) do { T A[n], B[n], R[n]; memcpy(A, &d, 8); memcpy(B, &s, 8); \
    for (int k = 0; k < n; k++) { T a = A[k], b = B[k]; (void)a; (void)b; R[k] = (expr); } memcpy(&d, R, 8); } while (0)
static inline int32_t clampi(int32_t v, int32_t lo, int32_t hi) { return v < lo ? lo : v > hi ? hi : v; }
static uint64_t mmx_shift(uint64_t d, unsigned n, int lane, int kind) {   /* kind 0 srl, 1 sra, 2 sll */
    if (lane == 8) return kind == 2 ? (n > 63 ? 0 : d << n) : (n > 63 ? 0 : d >> n);
    if (lane == 2) { uint16_t A[4]; memcpy(A, &d, 8);
        for (int k = 0; k < 4; k++) A[k] = kind == 0 ? (n > 15 ? 0 : A[k] >> n) : kind == 1 ? (uint16_t)((int16_t)A[k] >> (n > 15 ? 15 : n)) : (n > 15 ? 0 : A[k] << n);
        memcpy(&d, A, 8); return d; }
    uint32_t A[2]; memcpy(A, &d, 8);
    for (int k = 0; k < 2; k++) A[k] = kind == 0 ? (n > 31 ? 0 : A[k] >> n) : kind == 1 ? (uint32_t)((int32_t)A[k] >> (n > 31 ? 31 : n)) : (n > 31 ? 0 : A[k] << n);
    memcpy(&d, A, 8); return d;
}
static void mmx(struct cpu *c, const struct dins *dd, uint8_t op) {
    if (dd->osz == 2) bad(c, "SSE2 op");
    struct modrm m; decode_modrm(c, dd, &m);
    uint64_t *dst = &c->mm[m.reg];
    if (op == 0x6e) { *dst = rm_get(c, &m, 4); return; }
    if (op == 0x7e) { rm_set(c, &m, (uint32_t)*dst, 4); return; }
    if (op == 0x7f) { if (m.mod == 3) c->mm[m.rm] = *dst; else wr64(m.a, *dst); return; }
    if (op >= 0x71 && op <= 0x73) {
        uint8_t n = dd->imm; uint64_t *x = &c->mm[m.rm];
        int lane = op == 0x71 ? 2 : op == 0x72 ? 4 : 8, kind = m.reg == 2 ? 0 : m.reg == 4 ? 1 : m.reg == 6 ? 2 : -1;
        if (kind < 0 || (lane == 8 && kind == 1)) bad(c, "MMX shift");
        *x = mmx_shift(*x, n, lane, kind); return;
    }
    uint64_t s = m.mod == 3 ? c->mm[m.rm] : rd64(m.a), d = *dst;
    switch (op) {
    case 0x6f: d = s; break;
    case 0x60: { uint8_t A[8], B[8], R[8]; memcpy(A, &d, 8); memcpy(B, &s, 8); for (int k = 0; k < 4; k++) { R[2 * k] = A[k]; R[2 * k + 1] = B[k]; } memcpy(&d, R, 8); break; }
    case 0x61: { uint16_t A[4], B[4], R[4]; memcpy(A, &d, 8); memcpy(B, &s, 8); for (int k = 0; k < 2; k++) { R[2 * k] = A[k]; R[2 * k + 1] = B[k]; } memcpy(&d, R, 8); break; }
    case 0x62: d = (d & 0xffffffffu) | (s << 32); break;
    case 0x68: { uint8_t A[8], B[8], R[8]; memcpy(A, &d, 8); memcpy(B, &s, 8); for (int k = 0; k < 4; k++) { R[2 * k] = A[k + 4]; R[2 * k + 1] = B[k + 4]; } memcpy(&d, R, 8); break; }
    case 0x69: { uint16_t A[4], B[4], R[4]; memcpy(A, &d, 8); memcpy(B, &s, 8); for (int k = 0; k < 2; k++) { R[2 * k] = A[k + 2]; R[2 * k + 1] = B[k + 2]; } memcpy(&d, R, 8); break; }
    case 0x6a: d = (d >> 32) | (s & 0xffffffff00000000ull); break;
    case 0x63: { int16_t A[4], B[4]; int8_t R[8]; memcpy(A, &d, 8); memcpy(B, &s, 8); for (int k = 0; k < 4; k++) { R[k] = clampi(A[k], -128, 127); R[k + 4] = clampi(B[k], -128, 127); } memcpy(&d, R, 8); break; }
    case 0x67: { int16_t A[4], B[4]; uint8_t R[8]; memcpy(A, &d, 8); memcpy(B, &s, 8); for (int k = 0; k < 4; k++) { R[k] = clampi(A[k], 0, 255); R[k + 4] = clampi(B[k], 0, 255); } memcpy(&d, R, 8); break; }
    case 0x6b: { int32_t A[2], B[2]; int16_t R[4]; memcpy(A, &d, 8); memcpy(B, &s, 8); for (int k = 0; k < 2; k++) { R[k] = clampi(A[k], -32768, 32767); R[k + 2] = clampi(B[k], -32768, 32767); } memcpy(&d, R, 8); break; }
    case 0x64: LANES(int8_t, 8, a > b ? -1 : 0); break;
    case 0x65: LANES(int16_t, 4, a > b ? -1 : 0); break;
    case 0x66: LANES(int32_t, 2, a > b ? -1 : 0); break;
    case 0x74: LANES(uint8_t, 8, a == b ? 0xff : 0); break;
    case 0x75: LANES(uint16_t, 4, a == b ? 0xffff : 0); break;
    case 0x76: LANES(uint32_t, 2, a == b ? 0xffffffffu : 0); break;
    case 0xd1: d = mmx_shift(d, s > 255 ? 255 : (unsigned)s, 2, 0); break;
    case 0xd2: d = mmx_shift(d, s > 255 ? 255 : (unsigned)s, 4, 0); break;
    case 0xd3: d = mmx_shift(d, s > 255 ? 255 : (unsigned)s, 8, 0); break;
    case 0xe1: d = mmx_shift(d, s > 255 ? 255 : (unsigned)s, 2, 1); break;
    case 0xe2: d = mmx_shift(d, s > 255 ? 255 : (unsigned)s, 4, 1); break;
    case 0xf1: d = mmx_shift(d, s > 255 ? 255 : (unsigned)s, 2, 2); break;
    case 0xf2: d = mmx_shift(d, s > 255 ? 255 : (unsigned)s, 4, 2); break;
    case 0xf3: d = mmx_shift(d, s > 255 ? 255 : (unsigned)s, 8, 2); break;
    case 0xd5: LANES(int16_t, 4, (int16_t)((int32_t)a * b)); break;
    case 0xe5: LANES(int16_t, 4, (int16_t)(((int32_t)a * b) >> 16)); break;
    case 0xe4: LANES(uint16_t, 4, (uint16_t)(((uint32_t)a * b) >> 16)); break;
    case 0xf5: { int16_t A[4], B[4]; int32_t R[2]; memcpy(A, &d, 8); memcpy(B, &s, 8);
                 for (int k = 0; k < 2; k++) R[k] = (int32_t)((uint32_t)(A[2 * k] * B[2 * k]) + (uint32_t)(A[2 * k + 1] * B[2 * k + 1])); memcpy(&d, R, 8); break; }
    case 0xd8: LANES(uint8_t, 8, a > b ? a - b : 0); break;
    case 0xd9: LANES(uint16_t, 4, a > b ? a - b : 0); break;
    case 0xdc: LANES(uint8_t, 8, a + b > 255 ? 255 : a + b); break;
    case 0xdd: LANES(uint16_t, 4, a + b > 65535 ? 65535 : a + b); break;
    case 0xe8: LANES(int8_t, 8, clampi(a - b, -128, 127)); break;
    case 0xe9: LANES(int16_t, 4, clampi(a - b, -32768, 32767)); break;
    case 0xec: LANES(int8_t, 8, clampi(a + b, -128, 127)); break;
    case 0xed: LANES(int16_t, 4, clampi(a + b, -32768, 32767)); break;
    case 0xf8: LANES(uint8_t, 8, a - b); break;
    case 0xf9: LANES(uint16_t, 4, a - b); break;
    case 0xfa: LANES(uint32_t, 2, a - b); break;
    case 0xfb: d = d - s; break;
    case 0xfc: LANES(uint8_t, 8, a + b); break;
    case 0xfd: LANES(uint16_t, 4, a + b); break;
    case 0xfe: LANES(uint32_t, 2, a + b); break;
    case 0xd4: d = d + s; break;
    case 0xdb: d &= s; break;
    case 0xdf: d = ~d & s; break;
    case 0xeb: d |= s; break;
    case 0xef: d ^= s; break;
    case 0xda: LANES(uint8_t, 8, a < b ? a : b); break;
    case 0xde: LANES(uint8_t, 8, a > b ? a : b); break;
    case 0xea: LANES(int16_t, 4, a < b ? a : b); break;
    case 0xee: LANES(int16_t, 4, a > b ? a : b); break;
    case 0xe0: LANES(uint8_t, 8, (a + b + 1) >> 1); break;
    case 0xe3: LANES(uint16_t, 4, (a + b + 1) >> 1); break;
    case 0x70: { uint8_t o = dd->imm; uint16_t A[4], R[4]; memcpy(A, &s, 8); for (int k = 0; k < 4; k++) R[k] = A[(o >> (2 * k)) & 3]; memcpy(&d, R, 8); break; }
    default: bad(c, "MMX op");
    }
    *dst = d;
}

/* ---------------- host calls ---------------- */
typedef uint32_t u32;
#define T0 void
#define T1 u32
#define T2 u32, u32
#define T3 T2, u32
#define T4 T3, u32
#define T5 T4, u32
#define T6 T5, u32
#define T7 T6, u32
#define T8 T7, u32
#define T9 T8, u32
#define T10 T9, u32
#define T11 T10, u32
#define T12 T11, u32
#define T13 T12, u32
#define T14 T13, u32
#define T15 T14, u32
#define T16 T15, u32
#define V0
#define V1 a[0]
#define V2 a[0], a[1]
#define V3 V2, a[2]
#define V4 V3, a[3]
#define V5 V4, a[4]
#define V6 V5, a[5]
#define V7 V6, a[6]
#define V8 V7, a[7]
#define V9 V8, a[8]
#define V10 V9, a[9]
#define V11 V10, a[10]
#define V12 V11, a[11]
#define V13 V12, a[12]
#define V14 V13, a[13]
#define V15 V14, a[14]
#define V16 V15, a[15]
#define CALLN(CC, n) case n: if (isvoid) { ((void (CC *)(T##n))fn)(V##n); return 0; } return ((u32 (CC *)(T##n))fn)(V##n);
#define CALLS(CC) switch (n) { CALLN(CC, 0) CALLN(CC, 1) CALLN(CC, 2) CALLN(CC, 3) CALLN(CC, 4) CALLN(CC, 5) CALLN(CC, 6) \
    CALLN(CC, 7) CALLN(CC, 8) CALLN(CC, 9) CALLN(CC, 10) CALLN(CC, 11) CALLN(CC, 12) \
    CALLN(CC, 13) CALLN(CC, 14) CALLN(CC, 15) CALLN(CC, 16) }
#define CALLS1(CC) switch (n) { CALLN(CC, 1) CALLN(CC, 2) CALLN(CC, 3) CALLN(CC, 4) CALLN(CC, 5) CALLN(CC, 6) \
    CALLN(CC, 7) CALLN(CC, 8) CALLN(CC, 9) CALLN(CC, 10) CALLN(CC, 11) CALLN(CC, 12) \
    CALLN(CC, 13) CALLN(CC, 14) CALLN(CC, 15) CALLN(CC, 16) }
#define CALLS2(CC) switch (n) { CALLN(CC, 2) CALLN(CC, 3) CALLN(CC, 4) CALLN(CC, 5) CALLN(CC, 6) \
    CALLN(CC, 7) CALLN(CC, 8) CALLN(CC, 9) CALLN(CC, 10) CALLN(CC, 11) CALLN(CC, 12) \
    CALLN(CC, 13) CALLN(CC, 14) CALLN(CC, 15) CALLN(CC, 16) }
/* calls a host function with n 32-bit arguments (a[0] first) */
static u32 host_invoke(const void *fn, int conv, int isvoid, int n, const u32 *a) {
    switch (conv) {
    case CONV_STD: CALLS(__attribute__((stdcall))) break;
    case CONV_CDECL: CALLS(__attribute__((cdecl))) break;
    case CONV_THIS: CALLS1(__attribute__((thiscall))) break;
    case CONV_FAST: CALLS2(__attribute__((fastcall))) break;
    }
    yfatal("host_invoke: unsupported call (conv %d, %d args)", conv, n);
}

int raw_wsprintfA(const uint32_t *args);   /* user32.c: varargs read straight from the game stack */

static void host_dispatch(struct cpu *c, uint32_t idx) {
    if (idx >= THUNK_MAX || (!g_thunks[idx].fn && !g_thunks[idx].name)) bad(c, "bad host call");
    struct thunk *t = &g_thunks[idx];
    if (!t->fn) yfatal("unimplemented API called: %s (from %08x)", t->name, rd32(c->r[ESP]));
    uint32_t sp = c->r[ESP], ret = rd32(sp), *stk = (uint32_t *)PTR(sp + 4), args[16], rv;
    int n = t->nargs, popped;
    if (n == -2) { rv = raw_wsprintfA(stk); popped = 0; }
    else {
        if (n < 0 || n > 16) yfatal("interpreter: no usable signature for host call %s", t->name ? t->name : "?");
        int nreg = t->conv == CONV_THIS ? 1 : t->conv == CONV_FAST ? 2 : 0, ns = n - nreg;
        if (nreg > n) nreg = n, ns = 0;
        if (nreg >= 1) args[0] = c->r[ECX];
        if (nreg >= 2) args[1] = c->r[EDX];
        memcpy(args + nreg, stk, ns * 4);
        c->eip = ret;
        rv = host_invoke(t->fn, t->conv, t->isvoid, n, args);
        popped = t->conv == CONV_CDECL ? 0 : ns * 4;
    }
    c = t_cpu;
    c->r[EAX] = rv; c->r[ECX] = 0; c->r[EDX] = 0;
    c->lop = L_NONE; c->fl = (c->fl & ~ARITH) | ZF | PF;   /* as after the native trampoline's xor */
    c->r[ESP] = sp + 4 + popped;
    c->eip = ret;
}

/* ---------------- the interpreter loop ---------------- */
static void string_op(struct cpu *c, const struct dins *dd, uint8_t op) {
    int sz = (op & 1) ? dd->osz : 1;
    int d = (c->fl & DF) ? -sz : sz;
    uint32_t src_seg = dd->fs ? c->fs : 0;
    int rep = dd->rep;
    if (rep && !c->r[ECX]) return;
    switch (op) {
    case 0xa4: case 0xa5:   /* movs */
        if (rep && d > 0) {
            uint32_t n = c->r[ECX] * sz, s = c->r[ESI] + src_seg, t = c->r[EDI];
            if (t <= s || t >= s + n) memmove(PTR(t), PTR(s), n);
            else for (uint32_t i = 0; i < n; i++) PTR(t)[i] = PTR(s)[i];
            c->r[ESI] += n; c->r[EDI] += n; c->r[ECX] = 0; return;
        }
        do { wrsz(c->r[EDI], rdsz(c->r[ESI] + src_seg, sz), sz); c->r[ESI] += d; c->r[EDI] += d; } while (rep && --c->r[ECX]);
        return;
    case 0xaa: case 0xab:   /* stos */
        if (rep && d > 0 && sz == 1) { memset(PTR(c->r[EDI]), c->r[EAX] & 0xff, c->r[ECX]); c->r[EDI] += c->r[ECX]; c->r[ECX] = 0; return; }
        if (rep && d > 0 && sz == 4) { uint32_t v = c->r[EAX], n = c->r[ECX], t = c->r[EDI]; for (uint32_t i = 0; i < n; i++) wr32(t + 4 * i, v); c->r[EDI] += 4 * n; c->r[ECX] = 0; return; }
        do { wrsz(c->r[EDI], c->r[EAX], sz); c->r[EDI] += d; } while (rep && --c->r[ECX]);
        return;
    case 0xac: case 0xad:   /* lods */
        do { setr(c, EAX, rdsz(c->r[ESI] + src_seg, sz), sz); c->r[ESI] += d; } while (rep && --c->r[ECX]);
        return;
    case 0xae: case 0xaf:   /* scas */
        do {
            alu(c, 7, getr(c, EAX, sz), rdsz(c->r[EDI], sz), sz); c->r[EDI] += d;
            if (rep && --c->r[ECX] == 0) break;
        } while (rep && ((rep == 3) == ((c->la == c->lb))));
        return;
    case 0xa6: case 0xa7:   /* cmps */
        do {
            alu(c, 7, rdsz(c->r[ESI] + src_seg, sz), rdsz(c->r[EDI], sz), sz); c->r[ESI] += d; c->r[EDI] += d;
            if (rep && --c->r[ECX] == 0) break;
        } while (rep && ((rep == 3) == ((c->la == c->lb))));
        return;
    }
}

static void run(struct cpu *c);

static void op_0f(struct cpu *c, const struct dins *d) {
    uint8_t op = d->op2;
    struct modrm m;
    int sz = d->osz;
    if (op >= 0x80 && op <= 0x8f) { if (cond(c, op & 15)) c->eip += d->imm; return; }
    if (op >= 0x90 && op <= 0x9f) { decode_modrm(c, d, &m); rm_set(c, &m, cond(c, op & 15), 1); return; }
    if (op >= 0x40 && op <= 0x4f) { decode_modrm(c, d, &m); uint32_t v = rm_get(c, &m, sz); if (cond(c, op & 15)) setr(c, m.reg, v, sz); return; }
    if (op >= 0xc8 && op <= 0xcf) { c->r[op & 7] = __builtin_bswap32(c->r[op & 7]); return; }
    if ((op >= 0x60 && op <= 0x7f && op != 0x77) || op >= 0xd1) { mmx(c, d, op); return; }
    switch (op) {
    case 0x0b: {   /* ud2 + index: a call into host code, or the end of a guest_call */
        uint32_t idx = d->imm;
        if (idx == 0xffffffff) { c->eip = 0xffffffff; return; }
        host_dispatch(c, idx);
        return;
    }
    case 0x77: return;   /* emms */
    case 0x18: case 0x1f: decode_modrm(c, d, &m); return;   /* prefetch / nop */
    case 0x31: { uint64_t t = (uint64_t)now_ms() * 1000000; c->r[EAX] = t; c->r[EDX] = t >> 32; return; }
    case 0xa2: {
        uint32_t leaf = c->r[EAX];
        if (leaf == 0) { c->r[EAX] = 1; c->r[EBX] = 0x756e6547; c->r[EDX] = 0x49656e69; c->r[ECX] = 0x6c65746e; }
        else { c->r[EAX] = 0x673; c->r[EBX] = 0; c->r[ECX] = 0; c->r[EDX] = (1 << 0) | (1 << 4) | (1 << 8) | (1 << 15) | (1 << 23); }
        return;
    }
    case 0xa3: case 0xab: case 0xb3: case 0xbb: {   /* bt/bts/btr/btc r/m, reg */
        decode_modrm(c, d, &m);
        int32_t bit = (int32_t)getr(c, m.reg, sz);
        uint32_t a = m.a, v;
        if (m.mod == 3) { bit &= sz * 8 - 1; v = getr(c, m.rm, sz); }
        else { a += (bit >> 5) * 4; bit &= 31; v = rd32(a); }
        uint32_t f = flags(c); c->fl = (v >> bit) & 1 ? f | CF : f & ~CF;
        if (op == 0xab) v |= 1u << bit; else if (op == 0xb3) v &= ~(1u << bit); else if (op == 0xbb) v ^= 1u << bit; else return;
        if (m.mod == 3) setr(c, m.rm, v, sz); else wr32(a, v);
        return;
    }
    case 0xba: {
        decode_modrm(c, d, &m);
        uint32_t bit = d->imm & (sz * 8 - 1), v = rm_get(c, &m, sz);
        uint32_t f = flags(c); c->fl = (v >> bit) & 1 ? f | CF : f & ~CF;
        switch (m.reg) { case 4: return; case 5: v |= 1u << bit; break; case 6: v &= ~(1u << bit); break; case 7: v ^= 1u << bit; break; default: bad(c, "0f ba"); }
        rm_set(c, &m, v, sz);
        return;
    }
    case 0xa4: case 0xa5: case 0xac: case 0xad: {   /* shld/shrd */
        decode_modrm(c, d, &m);
        unsigned n = ((op & 1) ? c->r[ECX] : d->imm) & 31;
        if (!n) return;
        uint32_t d = rm_get(c, &m, sz), s = getr(c, m.reg, sz), r; int cf;
        if (sz != 4) bad(c, "16-bit shld/shrd");
        if (op < 0xa8) { r = (d << n) | (s >> (32 - n)); cf = (d >> (32 - n)) & 1; }
        else { r = (d >> n) | (s << (32 - n)); cf = (d >> (n - 1)) & 1; }
        setfl(c, r, 4, cf, ((r ^ d) & 0x80000000) != 0);
        rm_set(c, &m, r, 4);
        return;
    }
    case 0xaf: decode_modrm(c, d, &m); {
        int64_t r = (int64_t)sext(getr(c, m.reg, sz), sz) * sext(rm_get(c, &m, sz), sz);
        int ovf = r != sext((uint32_t)r, sz);
        setfl(c, (uint32_t)r, sz, ovf, ovf); setr(c, m.reg, (uint32_t)r, sz); return; }
    case 0xb0: case 0xb1: {
        int s = op & 1 ? sz : 1;
        decode_modrm(c, d, &m);
        uint32_t d = rm_get(c, &m, s), acc = getr(c, EAX, s);
        alu(c, 7, acc, d, s);
        if (acc == d) rm_set(c, &m, getr(c, m.reg, s), s); else setr(c, EAX, d, s);
        return;
    }
    case 0xb6: case 0xb7: case 0xbe: case 0xbf: {
        decode_modrm(c, d, &m);
        int s = op & 1 ? 2 : 1;
        uint32_t v = rm_get(c, &m, s);
        if (op >= 0xbe) v = (uint32_t)sext(v, s);
        setr(c, m.reg, v, sz);
        return;
    }
    case 0xbc: case 0xbd: {
        decode_modrm(c, d, &m);
        uint32_t v = rm_get(c, &m, sz), f = flags(c) & ~ZF;
        if (!v) { c->fl = f | ZF; return; }
        c->fl = f;
        setr(c, m.reg, op == 0xbc ? __builtin_ctz(v) : 31 - __builtin_clz(v), sz);
        return;
    }
    case 0xc0: case 0xc1: {
        int s = op & 1 ? sz : 1;
        decode_modrm(c, d, &m);
        uint32_t d = rm_get(c, &m, s), r = getr(c, m.reg, s);
        uint32_t sum = alu(c, 0, d, r, s);
        setr(c, m.reg, d, s); rm_set(c, &m, sum, s);
        return;
    }
    }
    bad(c, "unknown 0f opcode");
}

HOT void step(struct cpu *c) {
    const struct dins *d = fetch(c->eip);
    struct modrm m;
    uint8_t op = d->op;
    c->ieip = c->eip;
    c->eip += d->len;
    int sz = d->osz;
    if (op < 0x40 && (op & 7) < 6) {
        int alop = op >> 3, s = op & 1 ? sz : 1;
        uint32_t r;
        switch (op & 7) {
        case 0: case 1:
            decode_modrm(c, d, &m);
            r = alu(c, alop, rm_get(c, &m, s), getr(c, m.reg, s), s);
            if (alop != 7) rm_set(c, &m, r, s);
            break;
        case 2: case 3:
            decode_modrm(c, d, &m);
            r = alu(c, alop, getr(c, m.reg, s), rm_get(c, &m, s), s);
            if (alop != 7) setr(c, m.reg, r, s);
            break;
        default:
            r = alu(c, alop, getr(c, EAX, s), d->imm, s);
            if (alop != 7) setr(c, EAX, r, s);
            break;
        }
        return;
    }
    switch (op) {
    case 0x0f: op_0f(c, d); break;
    case 0x40 ... 0x47: setr(c, op & 7, incdec(c, getr(c, op & 7, sz), 0, sz), sz); break;
    case 0x48 ... 0x4f: setr(c, op & 7, incdec(c, getr(c, op & 7, sz), 1, sz), sz); break;
    case 0x50 ... 0x57: if (sz == 2) { c->r[ESP] -= 2; wr16(c->r[ESP], c->r[op & 7]); } else push(c, c->r[op & 7]); break;
    case 0x58 ... 0x5f: if (sz == 2) { setr(c, op & 7, rd16(c->r[ESP]), 2); c->r[ESP] += 2; } else { uint32_t v = pop(c); c->r[op & 7] = v; } break;
    case 0x60: { uint32_t sp = c->r[ESP]; for (int i = 0; i < 8; i++) push(c, i == ESP ? sp : c->r[i]); break; }
    case 0x61: for (int i = 7; i >= 0; i--) { uint32_t v = pop(c); if (i != ESP) c->r[i] = v; } break;
    case 0x68: push(c, d->imm); break;
    case 0x6a: push(c, (uint32_t)(int8_t)d->imm); break;
    case 0x69: case 0x6b: {
        decode_modrm(c, d, &m);
        int32_t b = op == 0x6b ? (int8_t)d->imm : sext(d->imm, sz);
        int64_t r = (int64_t)sext(rm_get(c, &m, sz), sz) * b;
        int ovf = r != sext((uint32_t)r, sz);
        setfl(c, (uint32_t)r, sz, ovf, ovf); setr(c, m.reg, (uint32_t)r, sz);
        break;
    }
    case 0x70 ... 0x7f: if (cond(c, op & 15)) c->eip += (int8_t)d->imm; break;
    case 0x80: case 0x81: case 0x82: case 0x83: {
        int s = op == 0x81 || op == 0x83 ? sz : 1;
        decode_modrm(c, d, &m);
        uint32_t b = op == 0x83 ? (uint32_t)(int8_t)d->imm : d->imm;
        uint32_t r = alu(c, m.reg, rm_get(c, &m, s), b, s);
        if (m.reg != 7) rm_set(c, &m, r, s);
        break;
    }
    case 0x84: case 0x85: { int s = op & 1 ? sz : 1; decode_modrm(c, d, &m); alu(c, 4, rm_get(c, &m, s), getr(c, m.reg, s), s); break; }
    case 0x86: case 0x87: {
        int s = op & 1 ? sz : 1; decode_modrm(c, d, &m);
        uint32_t a = rm_get(c, &m, s), b = getr(c, m.reg, s);
        rm_set(c, &m, b, s); setr(c, m.reg, a, s);
        break;
    }
    case 0x88: case 0x89: { int s = op & 1 ? sz : 1; decode_modrm(c, d, &m); rm_set(c, &m, getr(c, m.reg, s), s); break; }
    case 0x8a: case 0x8b: { int s = op & 1 ? sz : 1; decode_modrm(c, d, &m); setr(c, m.reg, rm_get(c, &m, s), s); break; }
    case 0x8c: decode_modrm(c, d, &m); rm_set(c, &m, m.reg == 4 ? 0x3b : 0x23, 2); break;   /* mov r/m, sreg: fs = 0x3b, others flat */
    case 0x8d: { decode_modrm(c, d, &m); setr(c, m.reg, d->fs ? m.a - c->fs : m.a, sz); break; }
    case 0x8f: { uint32_t v = pop(c); decode_modrm(c, d, &m); rm_set(c, &m, v, 4); break; }
    case 0x90: break;
    case 0x91 ... 0x97: { uint32_t t = getr(c, EAX, sz); setr(c, EAX, getr(c, op & 7, sz), sz); setr(c, op & 7, t, sz); break; }
    case 0x98: if (sz == 2) setr(c, EAX, (uint32_t)(int8_t)c->r[EAX], 2); else c->r[EAX] = (uint32_t)(int16_t)c->r[EAX]; break;
    case 0x99: if (sz == 2) setr(c, EDX, (c->r[EAX] & 0x8000) ? 0xffff : 0, 2); else c->r[EDX] = (int32_t)c->r[EAX] >> 31; break;
    case 0x9b: break;   /* fwait */
    case 0x9c: push(c, (flags(c) & 0x00fcffff) | 0x202); break;
    case 0x9d: c->fl = pop(c) & 0x00fcffff; c->lop = L_NONE; break;
    case 0x9e: { uint32_t f = flags(c); c->fl = (f & ~(SF | ZF | AF | PF | CF)) | ((c->r[EAX] >> 8) & (SF | ZF | AF | PF | CF)); break; }
    case 0x9f: setr(c, 4, (flags(c) & (SF | ZF | AF | PF | CF)) | 2, 1); break;
    case 0xa0: setr(c, EAX, rd8(d->imm + (d->fs ? c->fs : 0)), 1); break;
    case 0xa1: setr(c, EAX, rdsz(d->imm + (d->fs ? c->fs : 0), sz), sz); break;
    case 0xa2: wr8(d->imm + (d->fs ? c->fs : 0), c->r[EAX]); break;
    case 0xa3: wrsz(d->imm + (d->fs ? c->fs : 0), c->r[EAX], sz); break;
    case 0xa4: case 0xa5: case 0xa6: case 0xa7: case 0xaa: case 0xab: case 0xac: case 0xad: case 0xae: case 0xaf:
        string_op(c, d, op); break;
    case 0xa8: alu(c, 4, c->r[EAX] & 0xff, d->imm, 1); break;
    case 0xa9: alu(c, 4, getr(c, EAX, sz), d->imm, sz); break;
    case 0xb0 ... 0xb7: setr(c, op & 7, d->imm, 1); break;
    case 0xb8 ... 0xbf: setr(c, op & 7, d->imm, sz); break;
    case 0xc0: case 0xc1: case 0xd0: case 0xd1: case 0xd2: case 0xd3: {
        int s = op & 1 ? sz : 1;
        decode_modrm(c, d, &m);
        unsigned n = op <= 0xc1 ? d->imm : op <= 0xd1 ? 1 : c->r[ECX] & 0xff;
        rm_set(c, &m, shift(c, m.reg, rm_get(c, &m, s), n, s), s);
        break;
    }
    case 0xc2: { uint32_t r = pop(c); c->r[ESP] += d->imm; c->eip = r; break; }
    case 0xc3: c->eip = pop(c); break;
    case 0xc6: case 0xc7: { int s = op & 1 ? sz : 1; decode_modrm(c, d, &m); rm_set(c, &m, d->imm, s); break; }
    case 0xc8: {
        uint16_t n = d->imm; uint8_t lvl = d->imm2;
        if (lvl) bad(c, "enter with nesting level");
        push(c, c->r[EBP]); c->r[EBP] = c->r[ESP]; c->r[ESP] -= n;
        break;
    }
    case 0xc9: c->r[ESP] = c->r[EBP]; c->r[EBP] = pop(c); break;
    case 0xcc: bad(c, "int3 (crash in game code)");
    case 0xd7: setr(c, EAX, rd8(c->r[EBX] + (c->r[EAX] & 0xff) + (d->fs ? c->fs : 0)), 1); break;
    case 0xd8 ... 0xdf: x87(c, d, op); break;
    case 0xe0: case 0xe1: case 0xe2: {
        uint32_t f = op == 0xe2 ? 0 : flags(c);
        if (--c->r[ECX] && (op == 0xe2 || (op == 0xe1) == !!(f & ZF))) c->eip += (int8_t)d->imm;
        break;
    }
    case 0xe3: if (!c->r[ECX]) c->eip += (int8_t)d->imm; break;
    case 0xe8: push(c, c->eip); c->eip += d->imm; break;
    case 0xe9: c->eip += d->imm; break;
    case 0xeb: c->eip += (int8_t)d->imm; break;
    case 0xf1: g_loops[d->imm].fn(c); break;
    case 0xf4: bad(c, "hlt");
    case 0xf5: c->fl = flags(c) ^ CF; break;
    case 0xf6: case 0xf7: {
        int s = op & 1 ? sz : 1;
        decode_modrm(c, d, &m);
        uint32_t v = rm_get(c, &m, s);
        switch (m.reg) {
        case 0: case 1: alu(c, 4, v, d->imm, s); break;
        case 2: rm_set(c, &m, ~v, s); break;
        case 3: rm_set(c, &m, alu(c, 5, 0, v, s), s); break;
        case 4: case 5: {
            uint64_t r; uint32_t a = getr(c, EAX, s); int ovf;
            if (m.reg == 4) { r = (uint64_t)a * v; ovf = (r >> (s * 8)) != 0; }
            else { int64_t x = (int64_t)sext(a, s) * sext(v, s); r = (uint64_t)x; ovf = x != sext((uint32_t)x, s); }
            if (s == 1) setr(c, EAX, (uint32_t)r, 2);
            else { setr(c, EAX, (uint32_t)r, s); setr(c, EDX, (uint32_t)(r >> (s * 8)), s); }
            setfl(c, (uint32_t)r, s, ovf, ovf);
            break;
        }
        case 6: case 7: {
            if (!v) bad(c, "division by zero");
            if (s == 4) {
                uint64_t n = ((uint64_t)c->r[EDX] << 32) | c->r[EAX];
                if (m.reg == 6) { uint64_t q = n / v; if (q >> 32) bad(c, "divide overflow"); c->r[EAX] = q; c->r[EDX] = n % v; }
                else { int64_t sn = (int64_t)n, q = sn / (int32_t)v; if (q != (int32_t)q) bad(c, "divide overflow"); c->r[EAX] = q; c->r[EDX] = sn % (int32_t)v; }
            } else if (s == 2) {
                uint32_t n = ((c->r[EDX] & 0xffff) << 16) | (c->r[EAX] & 0xffff);
                if (m.reg == 6) { uint32_t q = n / v; if (q >> 16) bad(c, "divide overflow"); setr(c, EAX, q, 2); setr(c, EDX, n % v, 2); }
                else { int32_t q = (int32_t)n / (int16_t)v; if (q != (int16_t)q) bad(c, "divide overflow"); setr(c, EAX, q, 2); setr(c, EDX, (int32_t)n % (int16_t)v, 2); }
            } else {
                uint32_t n = c->r[EAX] & 0xffff;
                if (m.reg == 6) { uint32_t q = n / v; if (q >> 8) bad(c, "divide overflow"); setr(c, EAX, (q & 0xff) | ((n % v) << 8), 2); }
                else { int32_t q = (int16_t)n / (int8_t)v; if (q != (int8_t)q) bad(c, "divide overflow"); setr(c, EAX, (q & 0xff) | (((int16_t)n % (int8_t)v & 0xff) << 8), 2); }
            }
            break;
        }
        }
        break;
    }
    case 0xf8: c->fl = flags(c) & ~CF; break;
    case 0xf9: c->fl = flags(c) | CF; break;
    case 0xfc: c->fl &= ~DF; break;
    case 0xfd: c->fl |= DF; break;
    case 0xfe: case 0xff: {
        int s = op & 1 ? sz : 1;
        decode_modrm(c, d, &m);
        switch (m.reg) {
        case 0: rm_set(c, &m, incdec(c, rm_get(c, &m, s), 0, s), s); break;
        case 1: rm_set(c, &m, incdec(c, rm_get(c, &m, s), 1, s), s); break;
        case 2: { uint32_t t = rm_get(c, &m, 4); push(c, c->eip); c->eip = t; break; }
        case 4: c->eip = rm_get(c, &m, 4); break;
        case 6: push(c, rm_get(c, &m, 4)); break;
        default: bad(c, "ff /3 /5 /7");
        }
        break;
    }
    default:
        bad(c, "unknown opcode");
    }
}

static FILE *g_itrace; static uint64_t g_icount, g_iat = ~0ull, g_ihash;
/* YGO_PROFILE=file: instructions executed per address of the game's code, written at exit */
static uint32_t *g_prof;
void interp_profile_dump(void) {
    if (g_itrace) fflush(g_itrace);
    if (!g_prof) return;
    const char *f = getenv("YGO_PROFILE"); FILE *o = f ? fopen(f, "w") : NULL;
    if (!o) return;
    for (uint32_t i = 0; i < 0x1d9000; i++) if (g_prof[i]) fprintf(o, "%x %u\n", 0x401000 + i, g_prof[i]);
    fclose(o);
}
/* YGO_ITRACE=file: a hash of eip and registers every 64k instructions, for finding where two builds
 * part ways; YGO_ITRACE_AT=n also logs every instruction of the 64k block starting at n */
static void itrace_step(struct cpu *c) {
    g_icount++;
    for (int i = 0; i < 8; i++) g_ihash = (g_ihash ^ c->r[i]) * 0x100000001b3ull;
    g_ihash = (g_ihash ^ c->eip) * 0x100000001b3ull;
    if (g_icount - g_iat < 65536)
        fprintf(g_itrace, "%llu %08x %08x %08x %08x %08x %08x %08x %08x %08x f%08x\n", (unsigned long long)g_icount, c->eip,
                c->r[0], c->r[1], c->r[2], c->r[3], c->r[4], c->r[5], c->r[6], c->r[7], flags(c) & 0x8d5);
    if (!(g_icount & 65535)) fprintf(g_itrace, "%llu %016llx\n", (unsigned long long)g_icount, (unsigned long long)g_ihash);
}
static void run(struct cpu *c) {
    if (g_itrace) {
        for (;;) {
            itrace_step(c);
            step(c);
            c = t_cpu;
            if (c->eip == 0xffffffff) return;
        }
    }
    if (g_prof) {
        for (;;) {
            uint32_t e = c->eip - 0x401000;
            if (e < 0x1d9000) g_prof[e]++;
            step(c);
            c = t_cpu;
            if (c->eip == 0xffffffff) return;
        }
    }
    for (;;) {
        step(c);
        c = t_cpu;
        if (c->eip == 0xffffffff) return;
    }
}
void interp_init(void) {
    g_dtext = (calloc)(TEXT_HI - TEXT_LO, sizeof *g_dtext);
    g_dthunk = (calloc)(THUNK_MAX * THUNK_SIZE, sizeof *g_dthunk);
    if (getenv("YGO_PROFILE")) g_prof = (calloc)(0x1d9000, 4);
    if (getenv("YGO_ITRACE")) {
        g_itrace = fopen(getenv("YGO_ITRACE"), "w"); setvbuf(g_itrace, NULL, _IOLBF, 0);
        if (getenv("YGO_ITRACE_AT")) g_iat = strtoull(getenv("YGO_ITRACE_AT"), NULL, 10);
    }
}

/* ---------------- entry points ---------------- */
static struct cpu *cpu_get(void) {
    if (!t_cpu) {
        t_cpu = (calloc)(1, sizeof *t_cpu);
        t_cpu->fcw = 0x27f; memset(t_cpu->tag, 1, 8);
    }
    t_cpu->fs = (uint32_t)(uintptr_t)cur_teb();
    return t_cpu;
}
#define TRAP_ADDR (THUNK_BASE + (THUNK_MAX - 1) * THUNK_SIZE)
uint32_t interp_call(uint32_t fn, int conv, int n, const uint32_t *a) {
    struct cpu *c = cpu_get(), save = *c;
    int nreg = conv == CONV_THIS ? 1 : conv == CONV_FAST ? 2 : 0;
    if (nreg > n) nreg = n;
    if (cur_teb()->guest_sp) { c->r[ESP] = cur_teb()->guest_sp; cur_teb()->guest_sp = 0; }
    for (int i = n - 1; i >= nreg; i--) push(c, a[i]);
    push(c, TRAP_ADDR);
    c->r[EAX] = fn; c->r[ECX] = nreg > 0 ? a[0] : 0; c->r[EDX] = nreg > 1 ? a[1] : 0;
    c->r[EBX] = c->r[ESI] = c->r[EDI] = c->r[EBP] = 0;
    c->eip = fn;
    run(c);
    uint32_t rv = c->r[EAX];
    memcpy(c->r, save.r, sizeof c->r); c->eip = save.eip; c->ieip = save.ieip; c->fl = save.fl; c->lop = save.lop;
    c->la = save.la; c->lb = save.lb; c->lr = save.lr; c->lsz = save.lsz; c->lcf = save.lcf;
    return rv;
}
uint32_t interp_esp(void) { return t_cpu ? t_cpu->r[ESP] : 0; }
/* the thunk region's code under the interpreter: ud2 + index */
void interp_patch_thunk(uint8_t *p, uint32_t idx) { p[0] = 0x0f; p[1] = 0x0b; memcpy(p + 2, &idx, 4); }
