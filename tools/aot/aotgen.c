/* aotgen EXE FUNCTIONS.tsv BLOCKS.tsv OUTDIR NFILES [ONLY]
 * Translates the game's functions (as Ghidra found them, re/ghidra) ahead of time into C that
 * core/x86.c runs instead of interpreting them. Each instruction becomes a call to the interpreter's
 * own helpers (core/x86.h) on a local copy of the CPU state, so the C compiler keeps registers in
 * registers, drops flags nobody reads and folds the helpers down to the one case in use.
 * Anything not handled here falls back to the interpreter for that one instruction (FB), and control
 * flow the translation cannot follow hands the rest of the function to the interpreter (X).
 * ONLY: a file of hex function entries to limit the translation to. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdarg.h>

static uint8_t *g_img; static uint32_t g_base, g_size;
#define PTR(a) (g_img + ((uint32_t)(a) - g_base < g_size ? (uint32_t)(a) - g_base : 0))
#include "../../core/x86.h"

static void die(const char *fmt, ...) { va_list ap; va_start(ap, fmt); vfprintf(stderr, fmt, ap); va_end(ap); fputc('\n', stderr); exit(1); }

static void load_pe(const char *path) {
    FILE *f = fopen(path, "rb"); if (!f) die("cannot open %s", path);
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    uint8_t *file = malloc(n); if (fread(file, 1, n, f) != (size_t)n) die("short read"); fclose(f);
    uint32_t pe; memcpy(&pe, file + 0x3c, 4);
    uint16_t nsec, optsz; memcpy(&nsec, file + pe + 6, 2); memcpy(&optsz, file + pe + 20, 2);
    uint8_t *opt = file + pe + 24;
    memcpy(&g_base, opt + 28, 4); memcpy(&g_size, opt + 56, 4);
    g_img = calloc(1, g_size + 64);
    uint8_t *sec = opt + optsz;
    for (int i = 0; i < nsec; i++, sec += 40) {
        uint32_t va, raw, ptr; memcpy(&va, sec + 12, 4); memcpy(&raw, sec + 16, 4); memcpy(&ptr, sec + 20, 4);
        if (va + raw > g_size) raw = g_size - va;
        memcpy(g_img + va, file + ptr, raw);
    }
    free(file);
}

/* ---- functions and blocks ---- */
struct func { uint32_t entry; int thunk, sel, idx, nb; struct blk *b; };
struct blk { uint32_t start, end; };
static struct func *g_f; static int g_nf;
static int cmp_u32(const void *a, const void *b) { uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b; return x < y ? -1 : x > y; }
static struct func *func_at(uint32_t a) {
    int lo = 0, hi = g_nf - 1;
    while (lo <= hi) { int m = (lo + hi) / 2; if (g_f[m].entry == a) return &g_f[m]; if (g_f[m].entry < a) lo = m + 1; else hi = m - 1; }
    return NULL;
}
static void load_tsv(const char *funcs, const char *blocks, const char *only) {
    char line[4096];
    FILE *f = fopen(funcs, "r"); if (!f) die("cannot open %s", funcs);
    int cap = 8192; g_f = calloc(cap, sizeof *g_f);
    fgets(line, sizeof line, f);
    while (fgets(line, sizeof line, f)) {
        uint32_t e; unsigned sz; char name[512]; int th;
        if (sscanf(line, "%x\t%u\t%511s\t%d", &e, &sz, name, &th) != 4) continue;
        if (g_nf == cap) g_f = realloc(g_f, (cap *= 2) * sizeof *g_f);
        g_f[g_nf++] = (struct func){ .entry = e, .thunk = th, .sel = !th };
    }
    fclose(f);
    qsort(g_f, g_nf, sizeof *g_f, cmp_u32);
    if (only) {
        for (int i = 0; i < g_nf; i++) g_f[i].sel = 0;
        f = fopen(only, "r"); if (!f) die("cannot open %s", only);
        while (fgets(line, sizeof line, f)) { struct func *fn = func_at(strtoul(line, NULL, 16)); if (fn && !fn->thunk) fn->sel = 1; }
        fclose(f);
    }
    f = fopen(blocks, "r"); if (!f) die("cannot open %s", blocks);
    fgets(line, sizeof line, f);
    while (fgets(line, sizeof line, f)) {
        uint32_t s, e, fe;
        if (sscanf(line, "%x\t%x\t%x", &s, &e, &fe) != 3) continue;
        struct func *fn = func_at(fe);
        if (!fn || !fn->sel || e <= s) continue;
        fn->b = realloc(fn->b, (fn->nb + 1) * sizeof *fn->b);
        fn->b[fn->nb++] = (struct blk){ s, e };
    }
    fclose(f);
    for (int i = 0; i < g_nf; i++) {
        if (!g_f[i].nb) { g_f[i].sel = 0; continue; }
        qsort(g_f[i].b, g_f[i].nb, sizeof *g_f[i].b, cmp_u32);
        int found = 0;
        for (int j = 0; j < g_f[i].nb; j++) found |= g_f[i].b[j].start == g_f[i].entry;
        if (!found) g_f[i].sel = 0;
    }
}

/* ---- emitting ---- */
static FILE *o;
static struct func *cur;
static int is_label(uint32_t a) {
    int lo = 0, hi = cur->nb - 1;
    while (lo <= hi) { int m = (lo + hi) / 2; if (cur->b[m].start == a) return 1; if (cur->b[m].start < a) lo = m + 1; else hi = m - 1; }
    return 0;
}
static char *buf(void) { static char b[16][256]; static int i; return b[i++ & 15]; }
static const char *gr(int i, int s) {
    char *b = buf();
    if (s == 4) sprintf(b, "R.r[%d]", i);
    else if (s == 2) sprintf(b, "(R.r[%d] & 0xffff)", i);
    else if (i < 4) sprintf(b, "(R.r[%d] & 0xff)", i);
    else sprintf(b, "((R.r[%d] >> 8) & 0xff)", i - 4);
    return b;
}
static void sr(int i, const char *v, int s) {
    if (s == 4) fprintf(o, "R.r[%d] = %s; ", i, v);
    else fprintf(o, "setr(&R, %d, %s, %d); ", i, v, s);
}
static const char *ea(const struct dins *d, int with_fs) {
    char *b = buf(); int n = 0; b[0] = 0;
    if (d->base != 8) n += sprintf(b + n, "R.r[%d]", d->base);
    if (d->idx != 8) n += d->scale ? sprintf(b + n, "%s(R.r[%d] << %d)", n ? " + " : "", d->idx, d->scale) : sprintf(b + n, "%sR.r[%d]", n ? " + " : "", d->idx);
    if (d->disp || !n) n += sprintf(b + n, "%s0x%xu", n ? " + " : "", d->disp);
    if (with_fs && d->fs) sprintf(b + n, " + R.fs");
    return b;
}
static int mem(const struct dins *d) { return d->mod != 3 && d->mod != 0xff; }
static void decl_a(const struct dins *d) { if (mem(d)) fprintf(o, "uint32_t A = %s; ", ea(d, 1)); }
static const char *rmg(const struct dins *d, int s) {
    if (d->mod == 3) return gr(d->rm, s);
    return s == 4 ? "rd32(A)" : s == 2 ? "rd16(A)" : "rd8(A)";
}
static void rms(const struct dins *d, const char *v, int s) {
    if (d->mod == 3) sr(d->rm, v, s);
    else fprintf(o, "wr%d(A, %s); ", s * 8, v);
}
static const char *hx(uint32_t v) { char *b = buf(); sprintf(b, "0x%xu", v); return b; }
static void jmp(uint32_t t) { if (is_label(t)) fprintf(o, "goto L_%x;", t); else fprintf(o, "X(0x%xu);", t); }
static void fb(uint32_t a) { fprintf(o, "FB(0x%xu);", a); }

static void emit_call(uint32_t t, uint32_t ret) {
    struct func *f = func_at(t);
    if (f && f->sel) fprintf(o, "CALLD(F_%x, %d, 0x%xu, 0x%xu);", t, f->idx, t, ret);
    else fprintf(o, "CALLI(0x%xu, 0x%xu);", t, ret);
}
/* jmp [table + reg*4]: the jump-table entries that are blocks of this function become direct gotos */
static void emit_jmp_ind(const struct dins *d, const char *t) {
    fprintf(o, "{ uint32_t t_ = %s; ", t);
    if (mem(d) && d->base == 8 && d->idx != 8 && d->scale == 2 && !d->fs) {
        uint32_t seen[1024]; int n = 0;
        for (uint32_t k = 0; k < 1024; k++) {
            uint32_t e = rd32(d->disp + 4 * k);
            if (!is_label(e)) break;
            int dup = 0;
            for (int j = 0; j < n; j++) dup |= seen[j] == e;
            if (!dup) seen[n++] = e;
        }
        if (n) {
            fprintf(o, "switch (t_) { ");
            for (int j = 0; j < n; j++) fprintf(o, "case 0x%xu: goto L_%x; ", seen[j], seen[j]);
            fprintf(o, "} ");
        }
    }
    fprintf(o, "X(t_); }");
}

static int g_nfb, g_nins;
/* returns 1 when control never falls through to the next instruction */
static int emit_ins(uint32_t a, const struct dins *d, uint32_t next) {
    uint8_t op = d->op; int sz = d->osz;
    g_nins++;
    if (op < 0x40 && (op & 7) < 6) {
        int alop = op >> 3, s = op & 1 ? sz : 1;
        fprintf(o, "{ ");
        switch (op & 7) {
        case 0: case 1:
            decl_a(d);
            fprintf(o, "uint32_t r_ = alu(&R, %d, %s, %s, %d); ", alop, rmg(d, s), gr(d->reg, s), s);
            if (alop != 7) rms(d, "r_", s);
            break;
        case 2: case 3:
            decl_a(d);
            fprintf(o, "uint32_t r_ = alu(&R, %d, %s, %s, %d); ", alop, gr(d->reg, s), rmg(d, s), s);
            if (alop != 7) sr(d->reg, "r_", s);
            break;
        default:
            fprintf(o, "uint32_t r_ = alu(&R, %d, %s, %s, %d); ", alop, gr(EAX, s), hx(d->imm), s);
            if (alop != 7) sr(EAX, "r_", s);
        }
        fprintf(o, "}");
        return 0;
    }
    switch (op) {
    case 0x0f: {
        uint8_t o2 = d->op2;
        if (o2 >= 0x80 && o2 <= 0x8f) { fprintf(o, "if (cond(&R, %d)) ", o2 & 15); jmp(next + d->imm); return 0; }
        if (o2 >= 0x90 && o2 <= 0x9f) { fprintf(o, "{ "); decl_a(d); char v[32]; sprintf(v, "cond(&R, %d)", o2 & 15); rms(d, v, 1); fprintf(o, "}"); return 0; }
        if (o2 >= 0x40 && o2 <= 0x4f) {
            fprintf(o, "{ "); decl_a(d); fprintf(o, "uint32_t v_ = %s; if (cond(&R, %d)) { ", rmg(d, sz), o2 & 15); sr(d->reg, "v_", sz); fprintf(o, "} }");
            return 0;
        }
        if (o2 >= 0xc8 && o2 <= 0xcf) { fprintf(o, "R.r[%d] = __builtin_bswap32(R.r[%d]);", o2 & 7, o2 & 7); return 0; }
        if ((o2 >= 0x60 && o2 <= 0x7f && o2 != 0x77) || o2 >= 0xd1) break;
        switch (o2) {
        case 0x0b: fprintf(o, "X(0x%xu);", a); return 1;
        case 0x77: case 0x18: case 0x1f: return 0;
        case 0xa3: case 0xab: case 0xb3: case 0xbb:
            fprintf(o, "{ "); decl_a(d);
            fprintf(o, "int32_t bit_ = (int32_t)%s; ", gr(d->reg, sz));
            if (d->mod == 3) fprintf(o, "bit_ &= %d; uint32_t v_ = %s; ", sz * 8 - 1, gr(d->rm, sz));
            else fprintf(o, "uint32_t a_ = A + (bit_ >> 5) * 4; bit_ &= 31; uint32_t v_ = rd32(a_); ");
            fprintf(o, "uint32_t f_ = flags(&R); R.fl = (v_ >> bit_) & 1 ? f_ | CF : f_ & ~CF; ");
            if (o2 != 0xa3) {
                fprintf(o, o2 == 0xab ? "v_ |= 1u << bit_; " : o2 == 0xb3 ? "v_ &= ~(1u << bit_); " : "v_ ^= 1u << bit_; ");
                if (d->mod == 3) sr(d->rm, "v_", sz); else fprintf(o, "wr32(a_, v_); ");
            }
            fprintf(o, "}");
            return 0;
        case 0xba:
            if (d->reg < 4) break;
            fprintf(o, "{ "); decl_a(d);
            fprintf(o, "uint32_t v_ = %s, f_ = flags(&R); R.fl = (v_ >> %d) & 1 ? f_ | CF : f_ & ~CF; ", rmg(d, sz), d->imm & (sz * 8 - 1));
            if (d->reg != 4) {
                fprintf(o, d->reg == 5 ? "v_ |= 1u << %d; " : d->reg == 6 ? "v_ &= ~(1u << %d); " : "v_ ^= 1u << %d; ", d->imm & (sz * 8 - 1));
                rms(d, "v_", sz);
            }
            fprintf(o, "}");
            return 0;
        case 0xa4: case 0xa5: case 0xac: case 0xad:
            if (sz != 4) break;
            fprintf(o, "{ "); decl_a(d);
            if (o2 & 1) fprintf(o, "unsigned n_ = R.r[1] & 31; ");
            else fprintf(o, "unsigned n_ = %u; ", d->imm & 31);
            fprintf(o, "if (n_) { uint32_t d_ = %s, s_ = %s, r_; int cf_; ", rmg(d, 4), gr(d->reg, 4));
            if (o2 < 0xa8) fprintf(o, "r_ = (d_ << n_) | (s_ >> (32 - n_)); cf_ = (d_ >> (32 - n_)) & 1; ");
            else fprintf(o, "r_ = (d_ >> n_) | (s_ << (32 - n_)); cf_ = (d_ >> (n_ - 1)) & 1; ");
            fprintf(o, "setfl(&R, r_, 4, cf_, ((r_ ^ d_) & 0x80000000) != 0); "); rms(d, "r_", 4);
            fprintf(o, "} }");
            return 0;
        case 0xaf:
            fprintf(o, "{ "); decl_a(d);
            fprintf(o, "int64_t r_ = (int64_t)sext(%s, %d) * sext(%s, %d); int o_ = r_ != sext((uint32_t)r_, %d); setfl(&R, (uint32_t)r_, %d, o_, o_); ",
                    gr(d->reg, sz), sz, rmg(d, sz), sz, sz, sz);
            sr(d->reg, "(uint32_t)r_", sz); fprintf(o, "}");
            return 0;
        case 0xb0: case 0xb1: {
            int s = o2 & 1 ? sz : 1;
            fprintf(o, "{ "); decl_a(d);
            fprintf(o, "uint32_t d_ = %s, acc_ = %s; alu(&R, 7, acc_, d_, %d); if (acc_ == d_) { ", rmg(d, s), gr(EAX, s), s);
            rms(d, gr(d->reg, s), s); fprintf(o, "} else { "); sr(EAX, "d_", s); fprintf(o, "} }");
            return 0;
        }
        case 0xb6: case 0xb7: case 0xbe: case 0xbf: {
            int s = o2 & 1 ? 2 : 1;
            fprintf(o, "{ "); decl_a(d);
            fprintf(o, o2 >= 0xbe ? "uint32_t v_ = (uint32_t)sext(%s, %d); " : "uint32_t v_ = %s; (void)%d; ", rmg(d, s), s);
            sr(d->reg, "v_", sz); fprintf(o, "}");
            return 0;
        }
        case 0xbc: case 0xbd:
            fprintf(o, "{ "); decl_a(d);
            fprintf(o, "uint32_t v_ = %s, f_ = flags(&R) & ~ZF; if (!v_) R.fl = f_ | ZF; else { R.fl = f_; ", rmg(d, sz));
            sr(d->reg, o2 == 0xbc ? "(uint32_t)__builtin_ctz(v_)" : "(uint32_t)(31 - __builtin_clz(v_))", sz);
            fprintf(o, "} }");
            return 0;
        case 0xc0: case 0xc1: {
            int s = o2 & 1 ? sz : 1;
            fprintf(o, "{ "); decl_a(d);
            fprintf(o, "uint32_t d_ = %s, r_ = %s; uint32_t sum_ = alu(&R, 0, d_, r_, %d); ", rmg(d, s), gr(d->reg, s), s);
            sr(d->reg, "d_", s); rms(d, "sum_", s); fprintf(o, "}");
            return 0;
        }
        }
        break;
    }
    case 0x40 ... 0x47: case 0x48 ... 0x4f: {
        char v[96]; sprintf(v, "incdec(&R, %s, %d, %d)", gr(op & 7, sz), op >= 0x48, sz);
        sr(op & 7, v, sz);
        return 0;
    }
    case 0x50 ... 0x57: if (sz == 2) break; fprintf(o, "push(&R, R.r[%d]);", op & 7); return 0;
    case 0x58 ... 0x5f: if (sz == 2) break; fprintf(o, "{ uint32_t v_ = pop(&R); R.r[%d] = v_; }", op & 7); return 0;
    case 0x68: fprintf(o, "push(&R, 0x%xu);", d->imm); return 0;
    case 0x6a: fprintf(o, "push(&R, 0x%xu);", (uint32_t)(int8_t)d->imm); return 0;
    case 0x69: case 0x6b: {
        int32_t b = op == 0x6b ? (int8_t)d->imm : sext(d->imm, sz);
        fprintf(o, "{ "); decl_a(d);
        fprintf(o, "int64_t r_ = (int64_t)sext(%s, %d) * (int32_t)%d; int o_ = r_ != sext((uint32_t)r_, %d); setfl(&R, (uint32_t)r_, %d, o_, o_); ",
                rmg(d, sz), sz, b, sz, sz);
        sr(d->reg, "(uint32_t)r_", sz); fprintf(o, "}");
        return 0;
    }
    case 0x70 ... 0x7f: fprintf(o, "if (cond(&R, %d)) ", op & 15); jmp(next + (int8_t)d->imm); return 0;
    case 0x80 ... 0x83: {
        int s = op == 0x81 || op == 0x83 ? sz : 1;
        uint32_t b = op == 0x83 ? (uint32_t)(int8_t)d->imm : d->imm;
        fprintf(o, "{ "); decl_a(d);
        fprintf(o, "uint32_t r_ = alu(&R, %d, %s, 0x%xu, %d); ", d->reg, rmg(d, s), b, s);
        if (d->reg != 7) rms(d, "r_", s);
        fprintf(o, "}");
        return 0;
    }
    case 0x84: case 0x85: { int s = op & 1 ? sz : 1; fprintf(o, "{ "); decl_a(d); fprintf(o, "alu(&R, 4, %s, %s, %d); }", rmg(d, s), gr(d->reg, s), s); return 0; }
    case 0x86: case 0x87: {
        int s = op & 1 ? sz : 1;
        fprintf(o, "{ "); decl_a(d); fprintf(o, "uint32_t a_ = %s, b_ = %s; ", rmg(d, s), gr(d->reg, s));
        rms(d, "b_", s); sr(d->reg, "a_", s); fprintf(o, "}");
        return 0;
    }
    case 0x88: case 0x89: { int s = op & 1 ? sz : 1; fprintf(o, "{ "); decl_a(d); rms(d, gr(d->reg, s), s); fprintf(o, "}"); return 0; }
    case 0x8a: case 0x8b: { int s = op & 1 ? sz : 1; fprintf(o, "{ "); decl_a(d); sr(d->reg, rmg(d, s), s); fprintf(o, "}"); return 0; }
    case 0x8d: if (!mem(d)) break; sr(d->reg, ea(d, 0), sz); return 0;
    case 0x8f: fprintf(o, "{ uint32_t v_ = pop(&R); "); decl_a(d); rms(d, "v_", 4); fprintf(o, "}"); return 0;
    case 0x90: case 0x9b: return 0;
    case 0x91 ... 0x97: fprintf(o, "{ uint32_t t_ = %s; ", gr(EAX, sz)); sr(EAX, gr(op & 7, sz), sz); sr(op & 7, "t_", sz); fprintf(o, "}"); return 0;
    case 0x98: fprintf(o, sz == 2 ? "setr(&R, 0, (uint32_t)(int8_t)R.r[0], 2);" : "R.r[0] = (uint32_t)(int16_t)R.r[0];"); return 0;
    case 0x99: fprintf(o, sz == 2 ? "setr(&R, 2, (R.r[0] & 0x8000) ? 0xffff : 0, 2);" : "R.r[2] = (int32_t)R.r[0] >> 31;"); return 0;
    case 0x9c: fprintf(o, "push(&R, (flags(&R) & 0x00fcffff) | 0x202);"); return 0;
    case 0x9d: fprintf(o, "R.fl = pop(&R) & 0x00fcffff; R.lop = L_NONE;"); return 0;
    case 0x9e: fprintf(o, "{ uint32_t f_ = flags(&R); R.fl = (f_ & ~(SF | ZF | AF | PF | CF)) | ((R.r[0] >> 8) & (SF | ZF | AF | PF | CF)); }"); return 0;
    case 0x9f: fprintf(o, "setr(&R, 4, (flags(&R) & (SF | ZF | AF | PF | CF)) | 2, 1);"); return 0;
    case 0xa0: fprintf(o, "setr(&R, 0, rd8(0x%xu%s), 1);", d->imm, d->fs ? " + R.fs" : ""); return 0;
    case 0xa1: { char v[64]; sprintf(v, "rd%d(0x%xu%s)", sz * 8, d->imm, d->fs ? " + R.fs" : ""); sr(EAX, v, sz); return 0; }
    case 0xa2: fprintf(o, "wr8(0x%xu%s, R.r[0]);", d->imm, d->fs ? " + R.fs" : ""); return 0;
    case 0xa3: fprintf(o, "wr%d(0x%xu%s, R.r[0]);", sz * 8, d->imm, d->fs ? " + R.fs" : ""); return 0;
    case 0xa8: fprintf(o, "alu(&R, 4, R.r[0] & 0xff, 0x%xu, 1);", d->imm); return 0;
    case 0xa9: fprintf(o, "alu(&R, 4, %s, 0x%xu, %d);", gr(EAX, sz), d->imm, sz); return 0;
    case 0xb0 ... 0xb7: sr(op & 7, hx(d->imm), 1); return 0;
    case 0xb8 ... 0xbf: sr(op & 7, hx(d->imm), sz); return 0;
    case 0xc0: case 0xc1: case 0xd0: case 0xd1: case 0xd2: case 0xd3: {
        int s = op & 1 ? sz : 1; char n[32], v[128];
        if (op <= 0xc1) sprintf(n, "%u", d->imm); else if (op <= 0xd1) strcpy(n, "1"); else strcpy(n, "(R.r[1] & 0xff)");
        fprintf(o, "{ "); decl_a(d);
        sprintf(v, "shift(&R, %d, %s, %s, %d)", d->reg, rmg(d, s), n, s);
        rms(d, v, s); fprintf(o, "}");
        return 0;
    }
    case 0xc2: fprintf(o, "RET(%u);", d->imm); return 1;
    case 0xc3: fprintf(o, "RET(0);"); return 1;
    case 0xc6: case 0xc7: { int s = op & 1 ? sz : 1; fprintf(o, "{ "); decl_a(d); rms(d, hx(d->imm), s); fprintf(o, "}"); return 0; }
    case 0xc9: fprintf(o, "R.r[4] = R.r[5]; R.r[5] = pop(&R);"); return 0;
    case 0xcc: case 0xf4: fprintf(o, "X(0x%xu);", a); return 1;
    case 0xd7: fprintf(o, "setr(&R, 0, rd8(R.r[3] + (R.r[0] & 0xff)%s), 1);", d->fs ? " + R.fs" : ""); return 0;
    case 0xe0: case 0xe1: case 0xe2: {
        uint32_t t = next + (int8_t)d->imm;
        if (op == 0xe2) fprintf(o, "if (--R.r[1]) ");
        else fprintf(o, "if (--R.r[1] && %s(flags(&R) & ZF)) ", op == 0xe1 ? "" : "!");
        jmp(t);
        return 0;
    }
    case 0xe3: fprintf(o, "if (!R.r[1]) "); jmp(next + (int8_t)d->imm); return 0;
    case 0xe8: emit_call(next + d->imm, next); return 0;
    case 0xe9: jmp(next + d->imm); return 1;
    case 0xeb: jmp(next + (int8_t)d->imm); return 1;
    case 0xf5: fprintf(o, "R.fl = flags(&R) ^ CF;"); return 0;
    case 0xf6: case 0xf7: {
        int s = op & 1 ? sz : 1;
        if (d->reg == 6 || d->reg == 7) {
            if (s != 4) break;
            fprintf(o, "{ "); decl_a(d);
            fprintf(o, "uint32_t v_ = %s; uint64_t n_ = ((uint64_t)R.r[2] << 32) | R.r[0]; ", rmg(d, 4));
            if (d->reg == 6) fprintf(o, "if (!v_ || (n_ / v_) >> 32) FB(0x%xu); else { R.r[0] = (uint32_t)(n_ / v_); R.r[2] = (uint32_t)(n_ %% v_); } }", a);
            else fprintf(o, "int64_t sn_ = (int64_t)n_; if (!v_ || (v_ == 0xffffffffu && sn_ == INT64_MIN) || sn_ / (int32_t)v_ != (int32_t)(sn_ / (int32_t)v_)) FB(0x%xu); "
                            "else { R.r[0] = (uint32_t)(sn_ / (int32_t)v_); R.r[2] = (uint32_t)(sn_ %% (int32_t)v_); } }", a);
            return 0;
        }
        fprintf(o, "{ "); decl_a(d); fprintf(o, "uint32_t v_ = %s; ", rmg(d, s));
        switch (d->reg) {
        case 0: case 1: fprintf(o, "alu(&R, 4, v_, 0x%xu, %d); ", d->imm, s); break;
        case 2: rms(d, "~v_", s); break;
        case 3: { char v[64]; sprintf(v, "alu(&R, 5, 0, v_, %d)", s); rms(d, v, s); break; }
        case 4: case 5:
            fprintf(o, "uint32_t a_ = %s; uint64_t r_; int o_; ", gr(EAX, s));
            if (d->reg == 4) fprintf(o, "r_ = (uint64_t)a_ * v_; o_ = (r_ >> %d) != 0; ", s * 8);
            else fprintf(o, "int64_t x_ = (int64_t)sext(a_, %d) * sext(v_, %d); r_ = (uint64_t)x_; o_ = x_ != sext((uint32_t)x_, %d); ", s, s, s);
            if (s == 1) fprintf(o, "setr(&R, 0, (uint32_t)r_, 2); ");
            else { sr(EAX, "(uint32_t)r_", s); char v[64]; sprintf(v, "(uint32_t)(r_ >> %d)", s * 8); sr(EDX, v, s); }
            fprintf(o, "setfl(&R, (uint32_t)r_, %d, o_, o_); ", s);
            break;
        }
        fprintf(o, "}");
        return 0;
    }
    case 0xf8: fprintf(o, "R.fl = flags(&R) & ~CF;"); return 0;
    case 0xf9: fprintf(o, "R.fl = flags(&R) | CF;"); return 0;
    case 0xfc: fprintf(o, "R.fl &= ~DF;"); return 0;
    case 0xfd: fprintf(o, "R.fl |= DF;"); return 0;
    case 0xfe: case 0xff: {
        int s = op & 1 ? sz : 1;
        if (d->reg < 2) {
            char v[96]; sprintf(v, "incdec(&R, %s, %d, %d)", rmg(d, s), d->reg, s);
            fprintf(o, "{ "); decl_a(d); rms(d, v, s); fprintf(o, "}");
            return 0;
        }
        if (op == 0xfe) break;
        if (d->reg == 2) { fprintf(o, "{ "); decl_a(d); char t[32]; sprintf(t, "0x%xu", next); fprintf(o, "CALLI(%s, %s); }", rmg(d, 4), t); return 0; }
        if (d->reg == 4) { fprintf(o, "{ "); decl_a(d); emit_jmp_ind(d, rmg(d, 4)); fprintf(o, " }"); return 1; }
        if (d->reg == 6) { fprintf(o, "{ "); decl_a(d); fprintf(o, "push(&R, %s); }", rmg(d, 4)); return 0; }
        break;
    }
    }
    fb(a); g_nfb++;
    return 0;
}

static int g_nbail;
static void emit_func(struct func *f) {
    cur = f;
    fprintf(o, "void F_%x(struct cpu *c) {\n    ENTER;\n    goto L_%x;\n", f->entry, f->entry);
    for (int i = 0; i < f->nb; i++) {
        struct blk *b = &f->b[i];
        if (i && b->start < f->b[i - 1].end && b->start == f->b[i - 1].start) continue;
        fprintf(o, "L_%x:;\n", b->start);
        uint32_t a = b->start;
        int term = 0;
        while (a < b->end) {
            struct dins d;
            if (x86_decode(a, &d) || a + d.len > b->end) { fprintf(o, "    X(0x%xu);\n", a); term = 1; g_nbail++; break; }
            fprintf(o, "    ");
            term = emit_ins(a, &d, a + d.len) == 1;
            fprintf(o, "\n");
            a += d.len;
            if (term) break;
        }
        if (!term && !(i + 1 < f->nb && f->b[i + 1].start == b->end)) { fprintf(o, "    "); jmp(b->end); fprintf(o, "\n"); }
    }
    fprintf(o, "}\n");
}

int main(int argc, char **argv) {
    if (argc < 6) die("usage: aotgen EXE FUNCTIONS.tsv BLOCKS.tsv OUTDIR NFILES [ONLY]");
    load_pe(argv[1]);
    load_tsv(argv[2], argv[3], argc > 6 ? argv[6] : NULL);
    int nfiles = atoi(argv[5]), nsel = 0;
    for (int i = 0; i < g_nf; i++) if (g_f[i].sel) g_f[i].idx = nsel++;
    char path[4096];
    snprintf(path, sizeof path, "%s/aot.h", argv[4]);
    o = fopen(path, "w"); if (!o) die("cannot write %s", path);
    fprintf(o, "/* generated by tools/aot/aotgen.c */\n#include \"x86.h\"\n"
               "#define ENTER struct cpu R; aot_load(&R, c); const uint32_t esp0 = R.r[4]; (void)esp0\n"
               "#define X(t) do { R.eip = (t); aot_store(c, &R); aot_finish(c, esp0); return; } while (0)\n"
               "#define FB(a) do { aot_store(c, &R); c->eip = (a); aot_step(c); aot_load(&R, c); } while (0)\n"
               "#define RET(n) do { R.eip = pop(&R); R.r[4] += (n); aot_store(c, &R); return; } while (0)\n"
               "#define CALLD(f, i, t, ret) do { push(&R, ret); aot_store(c, &R); if (aot_on[i]) f(c); else aot_call(c, t, ret); aot_load(&R, c); \\\n"
               "    if (R.eip != (ret)) { aot_finish(c, esp0); return; } } while (0)\n"
               "#define CALLI(t, ret) do { uint32_t ct_ = (t); push(&R, ret); aot_store(c, &R); aot_call(c, ct_, ret); aot_load(&R, c); \\\n"
               "    if (R.eip != (ret)) { aot_finish(c, esp0); return; } } while (0)\n"
               "extern uint8_t aot_on[];\n");
    for (int i = 0; i < g_nf; i++) if (g_f[i].sel) fprintf(o, "void F_%x(struct cpu *c);\n", g_f[i].entry);
    fclose(o);
    snprintf(path, sizeof path, "%s/aot_tab.c", argv[4]);
    o = fopen(path, "w"); if (!o) die("cannot write %s", path);
    fprintf(o, "#include \"aot.h\"\nstatic const uint32_t addr[] = {\n");
    for (int i = 0; i < g_nf; i++) if (g_f[i].sel) fprintf(o, "0x%x,\n", g_f[i].entry);
    fprintf(o, "};\nstatic void (*const fn[])(struct cpu *) = {\n");
    for (int i = 0; i < g_nf; i++) if (g_f[i].sel) fprintf(o, "F_%x,\n", g_f[i].entry);
    fprintf(o, "};\nuint8_t aot_on[%d];\nstruct aot_table aot_table = { %d, addr, fn, aot_on };\n", nsel ? nsel : 1, nsel);
    fclose(o);
    /* spread functions over the files by size so they compile in about equal time */
    long *load = calloc(nfiles, sizeof *load);
    FILE **outs = calloc(nfiles, sizeof *outs);
    for (int k = 0; k < nfiles; k++) {
        snprintf(path, sizeof path, "%s/aot_%02d.c", argv[4], k);
        outs[k] = fopen(path, "w"); if (!outs[k]) die("cannot write %s", path);
        fprintf(outs[k], "#include \"aot.h\"\n");
    }
    for (int i = 0; i < g_nf; i++) {
        if (!g_f[i].sel) continue;
        int k = 0;
        for (int j = 1; j < nfiles; j++) if (load[j] < load[k]) k = j;
        o = outs[k];
        long before = ftell(o);
        emit_func(&g_f[i]);
        load[k] += ftell(o) - before;
    }
    for (int k = 0; k < nfiles; k++) fclose(outs[k]);
    fprintf(stderr, "aotgen: %d functions, %d instructions, %d fallbacks, %d undecodable\n", nsel, g_nins, g_nfb, g_nbail);
    return 0;
}
