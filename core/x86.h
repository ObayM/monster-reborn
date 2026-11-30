/* Shared pieces of the i386 interpreter: CPU state, memory access, lazy flags, ALU helpers and the
 * instruction decoder. core/x86.c runs instructions with them; the ahead-of-time translator
 * (tools/aot) emits C that calls the same helpers on a local copy of the CPU state, so translated
 * code computes exactly what the interpreter would. */
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#define HOT static inline __attribute__((always_inline))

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

/* ---------------- memory ---------------- */
#ifndef PTR
#define PTR(a) ((uint8_t *)(uintptr_t)(a))
#endif
HOT uint8_t rd8(uint32_t a) { return *PTR(a); }
HOT uint16_t rd16(uint32_t a) { uint16_t v; memcpy(&v, PTR(a), 2); return v; }
HOT uint32_t rd32(uint32_t a) { uint32_t v; memcpy(&v, PTR(a), 4); return v; }
HOT uint64_t rd64(uint32_t a) { uint64_t v; memcpy(&v, PTR(a), 8); return v; }
HOT void wr8(uint32_t a, uint8_t v) { *PTR(a) = v; }
HOT void wr16(uint32_t a, uint16_t v) { memcpy(PTR(a), &v, 2); }
HOT void wr32(uint32_t a, uint32_t v) { memcpy(PTR(a), &v, 4); }
HOT void wr64(uint32_t a, uint64_t v) { memcpy(PTR(a), &v, 8); }
HOT uint32_t rdsz(uint32_t a, int sz) { return sz == 4 ? rd32(a) : sz == 2 ? rd16(a) : rd8(a); }
HOT void wrsz(uint32_t a, uint32_t v, int sz) { if (sz == 4) wr32(a, v); else if (sz == 2) wr16(a, v); else wr8(a, v); }
static inline uint32_t mask(int sz) { return sz == 4 ? 0xffffffffu : sz == 2 ? 0xffff : 0xff; }
static inline uint32_t topbit(int sz) { return sz == 4 ? 0x80000000u : sz == 2 ? 0x8000 : 0x80; }
static inline int32_t sext(uint32_t v, int sz) { return sz == 4 ? (int32_t)v : sz == 2 ? (int16_t)v : (int8_t)v; }

HOT void push(struct cpu *c, uint32_t v) { c->r[ESP] -= 4; wr32(c->r[ESP], v); }
HOT uint32_t pop(struct cpu *c) { uint32_t v = rd32(c->r[ESP]); c->r[ESP] += 4; return v; }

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
HOT uint32_t flags(struct cpu *c) {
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
HOT int getcf(struct cpu *c) {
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
HOT void setfl(struct cpu *c, uint32_t r, int sz, int cf, int of) {
    uint32_t f = flags(c) & ~ARITH;
    r &= mask(sz);
    if (cf) f |= CF;
    if (parity(r)) f |= PF;
    if (!r) f |= ZF;
    if (r & topbit(sz)) f |= SF;
    if (of) f |= OF;
    c->fl = f;
}
HOT uint32_t shift(struct cpu *c, int op, uint32_t v, unsigned cnt, int sz) {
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

/* decodes the instruction at eip; 0 on success */
static inline int x86_decode(uint32_t eip, struct dins *d) {
    uint32_t p = eip;
    memset(d, 0, sizeof *d);
    d->osz = 4; d->base = d->idx = 8; d->mod = 0xff;
    for (;; p++) {
        switch (rd8(p)) {
        case 0x66: d->osz = 2; continue;
        case 0xf2: d->rep = 2; continue;
        case 0xf3: d->rep = 3; continue;
        case 0x64: d->fs = 1; continue;
        case 0xf0: case 0x26: case 0x2e: case 0x36: case 0x3e: continue;
        case 0x65: case 0x67: return -1;
        }
        break;
    }
    uint8_t op = rd8(p++);
    int modrm = 0, isz = 0, isz2 = 0;
    d->op = op;
    if (op == 0x0f) {
        uint8_t o = rd8(p++); d->op2 = o;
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
        uint8_t b = rd8(p++);
        d->mod = b >> 6; d->reg = (b >> 3) & 7; d->rm = b & 7;
        if (d->mod != 3) {
            if (d->rm == 4) {
                uint8_t sib = rd8(p++);
                d->idx = ((sib >> 3) & 7) == 4 ? 8 : (sib >> 3) & 7; d->scale = sib >> 6;
                if ((sib & 7) == 5 && d->mod == 0) { d->disp = rd32(p); p += 4; }
                else d->base = sib & 7;
            } else if (d->rm == 5 && d->mod == 0) { d->disp = rd32(p); p += 4; }
            else d->base = d->rm;
            if (d->mod == 1) d->disp += (uint32_t)(int8_t)rd8(p++);
            else if (d->mod == 2) { d->disp += rd32(p); p += 4; }
        }
        if ((op == 0xf6 || op == 0xf7) && d->reg < 2) isz = op == 0xf6 ? 1 : d->osz;
    }
    if (isz == 6) return -1;
    if (isz) { d->imm = isz == 4 ? rd32(p) : isz == 2 ? rd16(p) : rd8(p); p += isz; }
    if (isz2) { d->imm2 = rd8(p); p += isz2; }
    d->len = p - eip;
    return 0;
}

/* ---------------- translated code (tools/aot) ---------------- */
struct aot_table { uint32_t n; const uint32_t *addr; void (*const *fn)(struct cpu *); uint8_t *on; };
extern struct aot_table aot_table;
void aot_call(struct cpu *c, uint32_t target, uint32_t ret);
void aot_finish(struct cpu *c, uint32_t esp0);
void aot_step(struct cpu *c);
/* translated code keeps the integer state in a local copy, written back around calls into the interpreter */
#define AOT_STATE offsetof(struct cpu, st)
HOT void aot_load(struct cpu *R, const struct cpu *c) { memcpy(R, c, AOT_STATE); }
HOT void aot_store(struct cpu *c, const struct cpu *R) { memcpy(c, R, AOT_STATE); }
