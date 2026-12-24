/* Runs the original one instruction at a time and keeps track of where the value of each register came from (memory, a
 * register at entry, what a call returned) and what was done to it since. At a branch that never went the other way that
 * is worked out backwards: which value there would make it do so. The same for pointers that are about to crash it. */
#define _GNU_SOURCE
#ifdef __i386__
#include "win.h"
#include "x86.h"
#include "solve.h"
#include <signal.h>
#include <sys/mman.h>
#include <sys/uio.h>
#include <ucontext.h>
#include <unistd.h>

struct op { uint8_t k; uint32_t v; };
enum { T_NONE, T_MEM, T_REG, T_RET, T_OUT, T_COND, T_FPU };   /* the last two: .at is a comparison in g_fl */
struct tag { uint8_t kind, size, nop, fp, sure; uint16_t nth; uint32_t at, was; struct op op[6]; double mul, add; };   /* .sure: nothing else that could be different went into it */
struct flags { uint8_t on, fpu, size; struct tag a, b; uint32_t va, vb; double fa, fb; };
static struct tag T[8], g_ft[8]; static struct flags g_fl[256]; static int g_nfl;   /* the newest is the state of the flags */
static struct { uint32_t at, v; struct tag t; } g_slot[2048];
static struct { uint32_t to, idx, nth, arg; } g_given[16], g_out[64]; static int g_ngiven, g_nout;   /* pointers to its own variables that the call it's in and those before got */
static struct { struct flags f; uint8_t cc, was; } g_past[256]; static int g_npast; static const struct tag K = { .sure = 1 };
static struct solve_job J; static int g_in, g_push, g_again; static uint32_t g_ret, g_retesp, g_to, g_seed; static uint8_t g_retbyte;
int g_called; uint32_t g_calln;
static const uint8_t R[8] = { REG_EAX, REG_ECX, REG_EDX, REG_EBX, REG_ESP, REG_EBP, REG_ESI, REG_EDI };

static uint32_t rnd(void) { g_seed ^= g_seed << 13; g_seed ^= g_seed >> 17; g_seed ^= g_seed << 5; return g_seed; }
static uint32_t bits_of(int size) { return size >= 4 ? ~0u : (1u << 8 * size) - 1; }
static int get(uint32_t a, void *to, int n) { struct iovec l = { to, n }, r = { PTR(a), n }; return a > 0xffff && process_vm_readv(getpid(), &l, 1, &r, 1, 0) == n; }
static int constant(uint32_t a) { return a >= 0x401000 && a < 0x5f0000; }
static _Noreturn void finish(int how) { J.out->ended = how; _exit(0); }

static uint32_t apply(const struct tag *t, uint32_t x) {
    for (int i = 0; i < t->nop; i++) {
        uint32_t v = t->op[i].v;
        switch (t->op[i].k) {
        case '+': x += v; break; case '&': x &= v; break; case '|': x |= v; break; case '^': x ^= v; break; case '*': x *= v; break;
        case '<': x <<= v & 31; break; case '>': x >>= v & 31; break; case 's': x = (int32_t)x >> (v & 31); break;
        case 'b': x = (uint8_t)x; break; case 'B': x = (int8_t)x; break; case 'w': x = (uint16_t)x; break; case 'W': x = (int16_t)x; break;
        case 'd': x = v ? (uint32_t)((int64_t)(int32_t)x / (int32_t)v) : 0; break; case 'm': x = v ? (uint32_t)((int64_t)(int32_t)x % (int32_t)v) : 0; break;
        case 'D': x = v ? x / v : 0; break; case 'M': x = v ? x % v : 0; break; case 'n': x = -x; break;
        case '1': x = constant(v + x) ? rd8(v + x) : 0; break; case '4': x = constant(v + x) ? rd32(v + x) : 0; break;
        }
    }
    return x;
}
static uint32_t undo(const struct tag *t, uint32_t y) {   /* some x with apply(x) == y, if there is one */
    for (int i = t->nop; i--;) {
        uint32_t v = t->op[i].v;
        switch (t->op[i].k) {
        case '+': y -= v; break; case '^': y ^= v; break; case '*': y = v ? (uint32_t)((int32_t)y / (int64_t)(int32_t)v) : 0; break;
        case '<': y >>= v & 31; break; case '>': case 's': y <<= v & 31; break; case 'd': case 'D': y *= v; break; case 'n': y = -y; break;
        case '1': case '4': { int four = t->op[i].k == '4', s = rnd() % 256; for (int k = 0; k < 1024; k++) { uint32_t x = k < 256 ? (k + s) % 256 : k; if (four) x *= 4; if (constant(v + x) && (four ? rd32(v + x) : rd8(v + x)) == y) { y = x; break; } } break; }
        }
    }
    return y;
}
static void op(struct tag *t, int k, uint32_t v) {
    if (!t->kind || (k == '+' && !v)) return;
    if (k == '+' && t->nop && t->op[t->nop - 1].k == '+') { t->op[t->nop - 1].v += v; return; }
    if (t->nop == 6) { t->kind = T_NONE; return; }
    t->op[t->nop++] = (struct op){ k, v };
}
static int holds(int cc, uint32_t a, uint32_t b, int size) {
    int sh = 32 - 8 * size; uint32_t x = a << sh, y = b << sh, r = x - y; int c = x < y, z = !r, s = r >> 31, o = ((x ^ y) & (x ^ r)) >> 31, v;
    switch (cc >> 1) { case 0: v = o; break; case 1: v = c; break; case 2: v = z; break; case 3: v = c | z; break; case 4: v = s; break; case 5: v = !__builtin_parity((a - b) & 0xff); break; case 6: v = s != o; break; default: v = z | (s != o); }
    return v ^ (cc & 1);
}
static uint32_t rough(void) { static const uint16_t top[] = { 2, 4, 16, 80, 256, 4096 }; return rnd() % top[rnd() % 6]; }
static int put(const struct tag *t, uint32_t x, struct mut *out) {
    if (x < J.esp && x > J.esp - 0x20000) return 0;   /* a variable of its own: elsewhere in the C version */
    *out = (struct mut){ t->kind == T_MEM ? M_MEM : t->kind == T_REG ? M_REG : t->kind == T_OUT ? M_OUT : M_RET, t->size, t->nth, t->at, x, t->was };
    return 1;
}
static uint32_t fstat_(double a, double b) { return a < b ? 0x100 : a == b ? 0x4000 : a > b ? 0 : 0x4500; }
static int same(const struct tag *a, const struct tag *b) { return a->kind == b->kind && a->at == b->at && a->nth == b->nth && a->size == b->size && a->kind >= T_MEM && a->kind <= T_OUT; }
/* does f with x for t's value go the way it should */
static int goes(const struct flags *f, const struct tag *t, uint32_t x, int cc, int way) {
    return holds(cc, same(&f->a, t) ? apply(&f->a, x) : f->va, same(&f->b, t) ? apply(&f->b, x) : f->vb, f->size) == way;
}
/* 1: done, 0: don't know, -1: can't be */
static int solve(const struct flags *f, int cc, int want, struct mut *out, int depth) {
    if (!f->on || depth > 4) return 0;
    if (!f->a.kind && !f->b.kind) return f->a.sure && f->b.sure ? -1 : 0;
    int dead = 0;
    for (int s = rnd() & 1, k = 0; k < 2; k++, s ^= 1) {
        const struct tag *t = s ? &f->b : &f->a; uint32_t o = s ? f->va : f->vb, got[12]; int n = 0;
#define MEETS(y) (s ? holds(cc, o, y, f->size) == want : holds(cc, y, o, f->size) == want)
        if (!t->kind) continue;
        if (t->kind == T_COND) {
            for (int v = 0; v < 2; v++) if (MEETS(apply(t, v))) { int r = solve(&g_fl[t->at], t->nth, v, out, depth + 1); if (r > 0) return 1; dead = r < 0 && t->sure && (s ? &f->a : &f->b)->sure; }
            continue;
        }
        if (t->kind == T_FPU) {
            const struct flags *q = &g_fl[t->at];
            for (int w = 0; w < 2; w++) {
                const struct tag *u = w ? &q->b : &q->a; double z = w ? q->fa : q->fb; if (!u->kind || !u->mul) continue;
                for (int i = 0; i < 40; i++) {
                    static const double near[] = { 0, 1, -1, .5, -.5, 100, -100, 1e6, -1e6 }; float x = ((i < 18 ? z + near[i / 2] * (i & 1 ? .01 : 1) : (double)(int)(rnd() % 2000) - 1000) - u->add) / u->mul;
                    if (u->fp == 3) x = (int)x;
                    double v = x * u->mul + u->add; uint32_t bits; memcpy(&bits, &x, 4);
                    if (MEETS(apply(t, w ? fstat_(z, v) : fstat_(v, z)))) return put(u, u->fp == 3 ? (uint32_t)(int)x : bits, out);
                }
            }
            continue;
        }
        int past[24], np = 0, all = t->size == 1 ? 256 : 0;
        for (int i = g_npast < 256 ? 0 : g_npast - 256; i < g_npast && np < 24; i++) { const struct flags *q = &g_past[i & 255].f; if (same(&q->a, t) || same(&q->b, t)) past[np++] = i & 255; }
        for (int i = 0; i < 200 + 3 * np + all && n < 12; i++) {
            static const uint32_t also[] = { 0, 1, ~0u, 0x7fffffff, 0x80000000 };
            uint32_t x = i < 3 ? undo(t, o + (i == 2 ? -1 : i)) : i < 8 ? undo(t, also[i - 3]) : i < 40 ? 1u << (i - 8) : i >= 200 + 3 * np ? i - 200 - 3 * np : i >= 200 ? ({ const struct flags *q = &g_past[past[(i - 200) / 3]].f; int a = same(&q->a, t); undo(a ? &q->a : &q->b, (a ? q->vb : q->va) + i % 3 - 1); }) : i & 1 ? rough() : undo(t, o + rnd() % 64 - 32);
            x &= bits_of(t->size); int ok = goes(f, t, x, cc, want); for (int k = 0; k < np && ok; k++) ok = goes(&g_past[past[k]].f, t, x, g_past[past[k]].cc, g_past[past[k]].was);
            if (ok && x != t->was) got[n++] = x;
        }
        if (n) return put(t, got[rnd() & 1 ? 0 : rnd() % n], out);
        const struct tag *u = s ? &f->a : &f->b; if (t->sure && u->sure && (!u->kind || same(t, u))) dead = 1;
#undef MEETS
    }
    return -dead;
}
static void lead(uint32_t to, int cc, int want) {
    if (to - J.orig < 96 && rd8(to) == 0xe9) to += 5 + rd32(to + 1);
    int l = 0, h = J.nb; while (l < h) { int m = (l + h) / 2; if (J.b[m] < to) l = m + 1; else h = m; }
    if (l == J.nb || J.b[l] != to || J.hit[l]) return;
    struct solved *o = J.out; int had = 0; for (int i = 0; i < o->n; i++) had += o->l[i].block == l;
    struct mut m; if (o->n == 256 || had > 3) return;
    int r = solve(&g_fl[g_nfl], cc, want, &m, 0); o->state[l] |= r < 0 ? 1 : 2; if (r < 1) return;
    for (int i = 0; i < o->n; i++) if (o->l[i].block == l && !memcmp(&o->l[i].m, &m, sizeof m)) return;
    o->l[o->n].block = l; o->l[o->n].m = m; o->n++;
}
static void flip(uint32_t at, int call, int was, int r, const struct mut *m) {
    struct solved *o = J.out; int i = 0; while (i < o->nf && o->f[i].at != at) i++;
    if (i == MAXF) return;
    if (i == o->nf) o->nf++, memset(&o->f[i], 0, sizeof o->f[i]), o->f[i].at = at, o->f[i].call = call;
    o->f[i].seen |= 1 << was; if (r < 0) o->f[i].dead = 1; else if (r && !o->f[i].m.kind) o->f[i].m = *m;
}
static void flip_cond(uint32_t at, int cc, int was) { struct mut m = {0}; int r = solve(&g_fl[g_nfl], cc, !was, &m, 0); flip(at, 0, was, r, &m); }
/* t should be v, to go on */
static void want(const struct tag *t, uint32_t v) {
    if (t->kind < T_MEM || t->kind > T_OUT) return;
    uint32_t x = undo(t, v) & bits_of(t->size); if (apply(t, x) == v) put(t, x, &J.out->fix);
}
static void want_small(const struct tag *t) {
    if (t->kind < T_MEM || t->kind > T_OUT) return;
    for (int i = 0; i < 4 && !J.out->fix.kind; i++) { uint32_t x = undo(t, rnd() % 64 >> 2 * i) & bits_of(t->size); if (apply(t, x) < 64) put(t, x, &J.out->fix); }
}

static struct tag load(uint32_t a, int size) {
    struct tag t = {0}; uint32_t v = 0; if (!get(a, &v, size)) return t;
    int s = (a >> 2) & 2047;
    if (g_slot[s].at == (a & ~3u)) {
        uint32_t w; if (get(a & ~3u, &w, 4) && w == g_slot[s].v) { t = g_slot[s].t; if (a & 3) op(&t, '>', 8 * (a & 3)); if (size < 4) op(&t, size == 1 ? 'b' : 'w', 0); return t; }
    }
    if (constant(a) || (a < J.esp + 4 && a > J.esp - 0x20000)) {
        t.sure = constant(a); if (t.sure) return t;
        for (int i = g_nout, best = 256; i-- && i > g_nout - 64;) {   /* what a call left there */
            int off = a - g_out[i & 63].to; if (off < 0 || off >= best) continue;
            best = off; t.kind = T_OUT; t.size = size; t.nth = g_out[i & 63].nth; t.was = v; t.at = OUT_AT(g_out[i & 63].idx, g_out[i & 63].arg, off);
        }
        return t;
    }
    t.sure = 1; t.kind = T_MEM; t.size = size; t.at = a; t.was = v;
    int i = 0; while (i < J.out->nr && (J.out->r[i].at != a || J.out->r[i].size != size)) i++;
    if (i == J.out->nr && i < MAXR) { J.out->nr++; J.out->r[i].by = J.out->at; J.out->r[i].at = a; J.out->r[i].v = v; J.out->r[i].size = size; }
    return t;
}
static void store(uint32_t a, int size, const struct tag *t, uint32_t v) {
    int s = (a >> 2) & 2047;
    if (size == 4 && !(a & 3)) { g_slot[s].at = a; g_slot[s].v = v; if (t) g_slot[s].t = *t; else g_slot[s].t.kind = g_slot[s].t.sure = 0; }
    else if (g_slot[s].at == (a & ~3u)) g_slot[s].at = 0;
}
static struct tag reg(int i, int size) {
    if (size == 1 && i > 3) { struct tag t = T[i - 4]; op(&t, '>', 8); op(&t, 'b', 0); return t; }
    struct tag t = T[i]; if (size < 4) op(&t, size == 1 ? 'b' : 'w', 0); return t;
}
static void setreg(int i, int size, const struct tag *t) {
    if (size == 1 && i > 3) { T[i - 4].kind = T[i - 4].sure = 0; return; }
    if (t) T[i] = *t; else T[i].kind = T[i].sure = 0;
    T[4] = K;
}
static struct flags *newflags(void) { g_nfl = (g_nfl + 1) & 255; struct flags *f = &g_fl[g_nfl]; memset(f, 0, sizeof *f); return f; }
static void setflags(const struct tag *a, uint32_t va, const struct tag *b, uint32_t vb, int size) {
    struct flags *f = newflags(); f->on = 1; f->size = size; f->va = va; f->vb = vb;
    f->a = a ? *a : K; f->b = b ? *b : K;
    if (f->a.kind < T_COND && ((apply(&f->a, f->a.was) ^ va) & bits_of(size)) && f->a.kind) f->a.kind = f->a.sure = 0;
    if (f->b.kind < T_COND && ((apply(&f->b, f->b.was) ^ vb) & bits_of(size)) && f->b.kind) f->b.kind = f->b.sure = 0;
}

static void fpu(ucontext_t *uc, const struct dins *d, uint32_t a) {
    struct _libc_fpstate *s = uc->uc_mcontext.fpregs; if (!s) return;
    int top = (s->sw >> 11) & 7, mem = d->mod < 3, o = d->op, n = d->reg, i = d->rm;
#define ST(k) g_ft[(top + (k)) & 7]
#define VAL(k) ({ long double x_; memcpy(&x_, &s->_st[(k) & 7], 10); (double)x_; })
    struct tag t = {0}; double v = 0;
    if (mem) {
        int fp = o == 0xd8 || o == 0xd9 ? 1 : o == 0xdc || o == 0xdd ? 2 : 3, size = fp == 2 ? 8 : o == 0xde || o == 0xdf ? 2 : 4; uint8_t b[8] = {0};
        if (get(a, b, size)) {
            float f; int32_t w; memcpy(&f, b, 4); memcpy(&w, b, 4); if (fp == 2) memcpy(&v, b, 8); else v = fp == 1 ? f : size == 2 ? (int16_t)w : w;
            if (size <= 4) t = load(a, size); else if (!constant(a) && !(a < J.esp + 4 && a > J.esp - 0x20000)) { t.kind = T_MEM; t.size = 8; t.at = a; }
            if ((t.kind != T_MEM && t.kind != T_OUT) || t.nop) t.kind = T_NONE;
            t.fp = fp; t.mul = 1; t.add = 0;
        }
    } else if (o == 0xd8 || o == 0xdc || o == 0xde || o == 0xda || o == 0xdd) t = ST(i), v = VAL(i);
#define CMP() do { struct flags *f = newflags(); f->fpu = 1; f->a = ST(0); f->fa = VAL(0); f->b = t; f->fb = v; } while (0)
    int arith = o == 0xd8 || o == 0xdc || o == 0xde || (o == 0xda && mem);
    if (arith && (n == 2 || n == 3)) { if (o == 0xde && !mem) t = ST(1), v = VAL(1); CMP(); return; }
    if ((o == 0xda && !mem && n == 5) || (o == 0xdd && !mem && (n == 4 || n == 5))) { if (o == 0xda) t = ST(1), v = VAL(1); CMP(); return; }
    if (arith) {
        int back = !mem && o != 0xd8; struct tag *to = back ? &ST(i) : &ST(0); double x = back ? VAL(0) : v; int rev = back && n > 3 ? n ^ 1 : n;
        if (!to->kind && !back && t.kind) { *to = t; x = VAL(0); if (n > 3) rev = n ^ 1; }
        switch (rev) { case 0: to->add += x; break; case 1: to->mul *= x; to->add *= x; break; case 4: to->add -= x; break; case 5: to->mul = -to->mul; to->add = x - to->add; break; case 6: to->mul /= x; to->add /= x; break; default: to->kind = T_NONE; }
        return;
    }
    if (mem) {
        if (n == 0) { ST(-1) = t; return; }
        if ((n == 2 || n == 3) && (o == 0xd9 || o == 0xdb)) { store(a, 4, NULL, 0); return; }
        if (n == 5 && (o == 0xdb || o == 0xdf)) ST(-1).kind = T_NONE;
        return;
    }
    if (o == 0xd9) {
        if (n == 0) ST(-1) = ST(i);
        else if (n == 1) { struct tag x = ST(0); ST(0) = ST(i); ST(i) = x; }
        else if (n == 4 && i == 4) { memset(&t, 0, sizeof t); v = 0; CMP(); }
        else if (n == 4 && i == 0) { ST(0).mul = -ST(0).mul; ST(0).add = -ST(0).add; }
        else if (n == 5) ST(-1).kind = T_NONE;
        else ST(0).kind = ST(1).kind = T_NONE;
    } else if (o == 0xdd && n == 3) ST(i) = ST(0);
    else if (o == 0xdf && n == 4 && i == 0) {
        struct flags *f = &g_fl[g_nfl]; T[0] = (struct tag){0};
        if (f->fpu) { T[0].kind = T_FPU; T[0].at = g_nfl; }
    }
}

static int met(uint32_t f, int cc) {
    int c = f & 1, p = f >> 2 & 1, z = f >> 6 & 1, s = f >> 7 & 1, v = f >> 11 & 1, y;
    switch (cc >> 1) { case 0: y = v; break; case 1: y = c; break; case 2: y = z; break; case 3: y = c | z; break; case 4: y = s; break; case 5: y = p; break; case 6: y = s != v; break; default: y = z | (s != v); }
    return y ^ (cc & 1);
}
static void watch(greg_t *g, uint32_t next, uint32_t to, uint32_t esp) {
    g_called = -1; g_in = 1; g_to = J.out->to = to; g_ret = next; g_retesp = esp; g_retbyte = rd8(next); *PTR(next) = 0xcc; g[REG_EFL] &= ~0x100;
}
static void call(greg_t *g, uint32_t next, uint32_t to, const struct tag *t) {
    if (!J.is_code(to)) { want(t, J.dummy(rnd() % 5 < 3 ? g_push : (int)(rnd() % (g_push + 2)))); finish(2); }
    uint32_t esp = g[REG_ESP], v; g_ngiven = 0;
    for (int i = 0; i < g_push && i < 8; i++) if (get(esp + 4 * i, &v, 4) && v >= esp && v < J.esp) g_given[g_ngiven].to = v, g_given[g_ngiven++].arg = i;
    v = g[REG_ECX]; if (v >= esp && v < J.esp) g_given[g_ngiven].to = v, g_given[g_ngiven++].arg = OUT_ECX;
    watch(g, next, to, esp);
}
/* the instruction it is about to run */
static void step(ucontext_t *uc) {
    greg_t *g = uc->uc_mcontext.gregs; uint32_t eip = g[REG_EIP], a = 0, r[8]; struct dins d;
    if (!((eip >= 0x401000 && eip < 0x5da000) || eip - J.orig < 96) || ++J.out->steps > 100000) { g[REG_EFL] &= ~0x100; g_in = 2; return; }
    g[REG_EFL] |= 0x100; J.out->at = eip;
    for (int i = 0; i < 8; i++) r[i] = g[R[i]];
    if (x86_decode(eip, &d)) { memset(T, 0, sizeof T); newflags(); return; }
    int o = d.op, mem = d.mod < 3, sz = d.osz, bsz = o & 1 ? sz : 1; uint32_t next = eip + d.len; struct tag none = {0}, E = none;
    if (o == 0x0f) bsz = d.op2 & 1 ? 2 : 1;
    if (mem) {
        a = d.disp + (d.base < 8 ? r[d.base] : 0) + (d.idx < 8 ? r[d.idx] << d.scale : 0); uint8_t x;
        if (o != 0x8d && !d.fs && !get(a, &x, 1)) {
            int table = d.disp - 0x400000 < 0x700000;
            if (d.base < 8 && T[d.base].kind && !table) want(&T[d.base], J.fake);
            if (!J.out->fix.kind && d.idx < 8) want_small(&T[d.idx]);
            if (!J.out->fix.kind && d.base < 8 && table) want_small(&T[d.base]);
            finish(2);
        }
        if (constant(a) && (o == 0x8a || o == 0x8b || o == 0x0f || o == 0xff || o == 0x3a || o == 0x3b)) {   /* a table */
            int s = o == 0x0f || o == 0x8a || o == 0x3a ? 1 : 4;
            if (d.base == 8 && d.idx < 8) { E = T[d.idx]; op(&E, '<', d.scale); op(&E, s == 1 ? '1' : '4', d.disp); }
            else if (d.base < 8 && d.idx == 8) { E = T[d.base]; op(&E, s == 1 ? '1' : '4', d.disp); }
            if (o == 0x0f && (d.op2 & 1)) E.kind = T_NONE;
        }
    }
#define GETE(s) (d.fs ? none : !mem ? reg(d.rm, s) : E.kind ? E : load(a, s))
#define VALR(i, s) ((s) == 1 && (i) > 3 ? (r[(i) - 4] >> 8) & 0xff : r[i] & bits_of(s))
#define VALE(s) (mem ? ({ uint32_t v_ = 0; if (!d.fs) get(a, &v_, s); v_; }) : VALR(d.rm, s))
#define SETE(s, t, v) do { if (!mem) setreg(d.rm, s, t); else if (!d.fs) store(a, s, t, v); } while (0)
    int cc = o >= 0x70 && o < 0x80 ? o & 15 : o == 0x0f && d.op2 >= 0x80 && d.op2 < 0x90 ? d.op2 & 15 : -1;
    if (cc >= 0) {
        uint32_t to = next + (o == 0x0f ? d.imm : (uint32_t)(int8_t)d.imm); int y = met(g[REG_EFL], cc); g_push = 0; lead(y ? next : to, cc, !y);
        if (g_fl[g_nfl].on) { g_past[g_npast & 255].f = g_fl[g_nfl]; g_past[g_npast & 255].cc = cc; g_past[g_npast++ & 255].was = y; }
        return;
    }
    int alu = o < 0x40 && (o & 7) < 6 ? o >> 3 : (o >= 0x80 && o <= 0x83) ? d.reg : -1;
    if (alu >= 0) {
        int form = o < 0x40 ? o & 7 : 8, s = bsz; struct tag x, y = K; uint32_t vx, vy; int same = 0;
        if (form < 2) x = GETE(s), vx = VALE(s), y = reg(d.reg, s), vy = VALR(d.reg, s), same = !mem && d.rm == d.reg;
        else if (form < 4) x = reg(d.reg, s), vx = VALR(d.reg, s), y = GETE(s), vy = VALE(s), same = !mem && d.rm == d.reg;
        else if (form < 6) x = reg(0, s), vx = VALR(0, s), vy = d.imm;
        else x = GETE(s), vx = VALE(s), vy = o == 0x83 ? (uint32_t)(int8_t)d.imm : d.imm;
        vy &= bits_of(s); struct tag t = x; uint32_t v = 0; int f = 1;
        if (alu == 7 || alu == 5) { setflags(&x, vx, &y, vy, s); f = 0; if (alu == 7) return; }
        if (same && alu >= 5) { t = K; if (alu == 6) newflags(), f = 0; }
        else if (alu == 3) { t = none; f = 0; if (same) { flip_cond(eip, 2, g[REG_EFL] & 1); t.kind = T_COND; t.at = g_nfl; t.nth = 2; op(&t, 'n', 0); } if (!g_fl[g_nfl].on) t.kind = T_NONE; }
        else if (alu == 2) t = none, f = 0;
        else if (same) f = 1;
        else {
            if (alu != 5 && t.kind && y.kind && (rnd() & 1)) { struct tag q = t; t = y; y = q; uint32_t w = vx; vx = vy; vy = w; }
            static const char k[8] = "+|..&+^."; if (!t.kind && y.kind) { t = y; if (alu == 5) { op(&t, 'n', 0); op(&t, '+', vx); } else op(&t, k[alu], vx); }
            else op(&t, t.kind || (alu == 5 ? -vy : vy) ? k[alu] : '+', alu == 5 ? -vy : s == 1 && alu != 4 ? (uint32_t)(int8_t)vy : vy);
        }
        switch (alu) { case 0: v = vx + vy; break; case 1: v = vx | vy; break; case 4: v = vx & vy; break; case 5: v = vx - vy; break; case 6: v = vx ^ vy; break; }
        if (alu != 2 && alu != 3 && !same) t.sure = x.sure && y.sure;
        if (f) setflags(&t, v, NULL, 0, s);
        if (alu == 2 || alu == 3) { if (mem) t = none; if (form >= 2 && form < 4) setreg(d.reg, s, &t); else if (form < 6 && form > 3) setreg(0, s, &t); else if (!mem) setreg(d.rm, s, &t); else store(a, 1, NULL, 0); return; }
        if (form == 2 || form == 3) setreg(d.reg, s, &t); else if (form == 4 || form == 5) setreg(0, s, &t); else SETE(s, &t, v);
        return;
    }
    switch (o) {
    case 0x40 ... 0x4f: { int i = o & 7; op(&T[i], '+', o < 0x48 ? 1 : -1); setflags(&T[i], r[i] + (o < 0x48 ? 1 : -1), NULL, 0, 4); break; }
    case 0x50 ... 0x57: store(r[4] - 4, 4, &T[o & 7], r[o & 7]); g_push++; break;
    case 0x58 ... 0x5f: T[o & 7] = load(r[4], 4); break;
    case 0x68: case 0x6a: store(r[4] - 4, 4, &K, o == 0x6a ? (uint32_t)(int8_t)d.imm : d.imm); g_push++; break;
    case 0x69: case 0x6b: { struct tag t = GETE(sz); op(&t, '*', o == 0x6b ? (uint32_t)(int8_t)d.imm : d.imm); setreg(d.reg, sz, &t); newflags(); break; }
    case 0x84: case 0x85: case 0xa8: case 0xa9: {
        struct tag x = o < 0x90 ? GETE(bsz) : reg(0, bsz); uint32_t v = o < 0x90 ? VALE(bsz) : VALR(0, bsz), w = o < 0x90 ? VALR(d.reg, bsz) : d.imm;
        if (o < 0x90 && !mem && d.rm == d.reg) { setflags(&x, v, NULL, 0, bsz); break; }
        if (x.kind || o > 0x90) op(&x, '&', w); else { x = reg(d.reg, bsz); op(&x, '&', v); }
        setflags(&x, v & w, NULL, 0, bsz); break;
    }
    case 0x86: case 0x87: if (mem) { setreg(d.reg, bsz, NULL); store(a, bsz, NULL, 0); } else { struct tag x = reg(d.rm, bsz), y = reg(d.reg, bsz); setreg(d.rm, bsz, &y); setreg(d.reg, bsz, &x); } break;
    case 0x91 ... 0x97: { struct tag x = T[0]; T[0] = T[o & 7]; T[o & 7] = x; break; }
    case 0xe9: if (eip - J.orig < 96) { uint32_t to; if (get(r[4], &to, 4) && to - J.addr < 32 && rd8(eip - 5) == 0x68 && rd32(eip - 4) == to) watch(g, to, next + d.imm, r[4] + 4); } break;   /* a call that was moved, see clean_stub */
    case 0xc2: case 0xc3: if (r[4] != J.esp) { J.out->fix = (struct mut){ M_POPS, 0, 0, 0, (int)(J.esp - r[4]) / 4 }; finish(2); } break;
    case 0x90: case 0xeb: case 0x9b: break;
    case 0x88: case 0x89: { struct tag t = reg(d.reg, bsz); SETE(bsz, &t, VALR(d.reg, bsz)); break; }
    case 0x8a: case 0x8b: { struct tag t = GETE(bsz); setreg(d.reg, bsz, &t); break; }
    case 0xa0: case 0xa1: { struct tag t = load(d.imm, bsz); setreg(0, bsz, d.fs ? NULL : &t); break; }
    case 0xa2: case 0xa3: { struct tag t = reg(0, bsz); if (!d.fs) store(d.imm, bsz, &t, r[0]); break; }
    case 0xb0 ... 0xb7: setreg(o & 7, 1, &K); break;
    case 0xb8 ... 0xbf: setreg(o & 7, sz, &K); break;
    case 0xc6: case 0xc7: SETE(bsz, &K, d.imm); break;
    case 0x8d: {
        struct tag t = none; uint32_t vb = d.base < 8 ? r[d.base] : 0, vi = d.idx < 8 ? r[d.idx] << d.scale : 0;
        if (d.base < 8 && d.base == d.idx) { t = T[d.base]; op(&t, '*', 1 + (1 << d.scale)); op(&t, '+', d.disp); }
        else if (d.base < 8 && T[d.base].kind && !(d.idx < 8 && T[d.idx].kind && (rnd() & 1))) { t = T[d.base]; op(&t, '+', vi + d.disp); }
        else if (d.idx < 8) { t = T[d.idx]; op(&t, '<', d.scale); op(&t, '+', vb + d.disp); }
        else if (d.base < 8) t.sure = T[d.base].sure;
        if (d.base < 8 && d.idx < 8 && d.base != d.idx) t.sure = T[d.base].sure && T[d.idx].sure;
        setreg(d.reg, sz, &t); break;
    }
    case 0x8f: SETE(4, NULL, 0); break;
    case 0x98: op(&T[0], 'W', 0); break;
    case 0x99: T[2] = T[0]; op(&T[2], 's', 31); break;
    case 0xc9: T[5] = load(r[5], 4); break;
    case 0xc0: case 0xc1: case 0xd0 ... 0xd3: {
        int n = o < 0xd0 ? d.imm : o < 0xd2 ? 1 : r[1] & 31, k = d.reg == 4 || d.reg == 6 ? '<' : d.reg == 5 ? '>' : d.reg == 7 ? 's' : 0; struct tag t = GETE(bsz);
        uint32_t v = VALE(bsz); if (k == 's' && bsz < 4) op(&t, bsz == 1 ? 'B' : 'W', 0);
        if (!k) t = none; else op(&t, k, n);
        if (t.kind) setflags(&t, apply(&t, t.was), NULL, 0, bsz); else newflags();
        v = k == '<' ? v << n : k == '>' ? v >> n : (uint32_t)((int32_t)(v << (32 - 8 * bsz)) >> (32 - 8 * bsz) >> n); SETE(bsz, &t, v); break;
    }
    case 0xf6: case 0xf7: {
        struct tag t = GETE(bsz); uint32_t v = VALE(bsz);
        if (d.reg < 2) { op(&t, '&', d.imm); setflags(&t, v & d.imm, NULL, 0, bsz); }
        else if (d.reg == 2) { op(&t, '^', ~0u); SETE(bsz, &t, ~v); }
        else if (d.reg == 3) { setflags(NULL, 0, &t, v, bsz); op(&t, 'n', 0); SETE(bsz, &t, -v); }
        else {
            newflags(); if (bsz < 4) { T[0].kind = T[2].kind = T_NONE; break; }
            if (d.reg < 6) { op(&T[0], '*', v); T[2].kind = T_NONE; }
            else { struct tag q = T[0]; T[2] = q; op(&T[2], d.reg == 6 ? 'M' : 'm', v); op(&T[0], d.reg == 6 ? 'D' : 'd', v); if (!v) { want(&t, 1 + rnd() % 3); finish(2); } }
        }
        break;
    }
    case 0xfe: case 0xff:
        if (d.reg < 2) { struct tag t = GETE(bsz); uint32_t v = VALE(bsz) + (d.reg ? -1 : 1); op(&t, '+', d.reg ? -1 : 1); setflags(&t, v, NULL, 0, bsz); SETE(bsz, &t, v); }
        else if (d.reg == 6) { struct tag t = GETE(4); store(r[4] - 4, 4, &t, VALE(4)); g_push++; }
        else if (d.reg == 2) { struct tag t = GETE(4); call(g, next, VALE(4), &t); }
        else if (d.reg == 4 && mem && d.base == 8 && d.idx < 8 && d.scale == 2 && constant(d.disp)) {
            struct tag t = T[d.idx]; if (!t.kind || t.kind > T_OUT || apply(&t, t.was) != r[d.idx]) break;
            for (int k = 0; k < J.nb && J.out->n < 256; k++) if (!J.hit[k]) for (uint32_t i = 0, no = 0; i < 1024 && !no; i++) {
                uint32_t to = rd32(d.disp + 4 * i); no = to < 0x401000 || to >= 0x5da000; if (to != J.b[k]) continue;
                uint32_t x = undo(&t, i) & bits_of(t.size); if (apply(&t, x) != i) continue;
                J.out->l[J.out->n].block = k; put(&t, x, &J.out->l[J.out->n++].m); break;
            }
        } else if (d.reg == 4) { struct tag t = GETE(4); if (!J.is_code(VALE(4))) { want(&t, J.dummy(rnd() % 5)); finish(2); } }
        break;
    case 0xe8: call(g, next, next + d.imm, &none); break;
    case 0xa4 ... 0xa7: case 0xaa ... 0xaf:
        T[6].kind = T[7].kind = T_NONE; if (d.rep) T[1].kind = T_NONE; if (o == 0xac || o == 0xad) T[0].kind = T_NONE; if (o == 0xa6 || o == 0xa7 || o == 0xae || o == 0xaf) newflags(); break;
    case 0xd8 ... 0xdf: fpu(uc, &d, a); break;
    case 0x0f:
        if (d.op2 == 0xb6 || d.op2 == 0xb7 || d.op2 == 0xbe || d.op2 == 0xbf) { struct tag t = GETE(bsz); if (d.op2 > 0xb8) op(&t, bsz == 1 ? 'B' : 'W', 0); setreg(d.reg, sz, &t); break; }
        if (d.op2 >= 0x90 && d.op2 < 0xa0) { struct tag t = none; flip_cond(eip, d.op2 & 15, met(g[REG_EFL], d.op2 & 15)); if (g_fl[g_nfl].on) { t.kind = T_COND; t.sure = 1; t.at = g_nfl; t.nth = d.op2 & 15; } SETE(1, &t, 0); break; }
        if (d.op2 == 0xaf) { struct tag t = reg(d.reg, sz), u = GETE(sz); if (t.kind) op(&t, '*', VALE(sz)); else { t = u; op(&t, '*', VALR(d.reg, sz)); } setreg(d.reg, sz, &t); newflags(); break; }
        /* fallthrough */
    default: T[0].kind = T[1].kind = T[2].kind = T_NONE; if (d.mod == 3) T[d.rm].kind = T_NONE; if (d.mod != 0xff) T[d.reg].kind = T_NONE; newflags();
    }
}
static void trap(int sig, siginfo_t *si, void *uc_) {
    ucontext_t *uc = uc_; greg_t *g = uc->uc_mcontext.gregs; uint32_t eip = g[REG_EIP];
    if (si->si_code == SI_KERNEL || si->si_code == TRAP_BRKPT) {
        if (g_in != 1 || eip - 1 != g_ret) finish(3);
        *PTR(g_ret) = g_retbyte; g[REG_EIP] = g_ret;
        if ((uint32_t)g[REG_ESP] < g_retesp) { g_again = 1; g[REG_EFL] |= 0x100; return; }   /* it called itself, further down */
        for (int i = 0; i < g_ngiven; i++) if (g_called >= 0 && J.addr_of(g_called) == g_to && (g_called != DUMMY_IDX || g_given[i].arg != OUT_ECX)) { g_given[i].idx = g_called; g_given[i].nth = g_calln; g_out[g_nout++ & 63] = g_given[i]; }
        g_in = 0; J.out->in = -1; g_push = 0; T[0] = T[1] = T[2] = (struct tag){0}; memset(g_ft, 0, sizeof g_ft); newflags();
        if (g_called >= 0 && J.addr_of(g_called) == g_to) { T[0].kind = T_RET; T[0].sure = 1; T[0].size = 4; T[0].at = g_called; T[0].nth = g_calln; T[0].was = g[REG_EAX]; flip(g_ret, 1, g[REG_EAX] != 0, 1, &(struct mut){ M_RET, 4, g_calln, g_called, !g[REG_EAX], g[REG_EAX] }); }
        step(uc); return;
    }
    if (g_again) { g_again = 0; *PTR(g_ret) = 0xcc; g[REG_EFL] &= ~0x100; return; }
    if (g_in) { g[REG_EFL] &= ~0x100; return; }
    step(uc);
}
static void crash(int sig, siginfo_t *si, void *uc_) {
    if (g_in == 1 && g_called >= 0 && J.addr_of(g_called) == g_to) J.out->fix = (struct mut){ M_SKIP, 4, g_calln, g_called, rnd() % 3 ? rnd() % 2 : J.fake, 0 };
    else if (g_in == 1) for (int i = 0; i < g_push && !J.out->fix.kind; i++) {   /* maybe one of its arguments */
        uint32_t a = g_retesp + 4 * i, v; int s = (a >> 2) & 2047; if (g_slot[s].at != a) continue;
        if (!get(g_slot[s].v, &v, 4)) want(&g_slot[s].t, J.fake);
    }
    finish(sig == SIGALRM ? 4 : 2);
}
uint32_t solve_begin(const struct solve_job *j) {
    J = *j; g_seed = j->seed | 1; g_npast = 0; memset(J.out, 0, offsetof(struct solved, l)); memset(J.out->state, 0, J.nb); J.out->nf = J.out->nr = 0; memset(T, 0, sizeof T); T[4] = K; memset(g_ft, 0, sizeof g_ft); memset(g_slot, 0, sizeof g_slot); newflags(); g_in = g_push = g_again = g_nout = g_ngiven = 0; J.out->in = -1;
    T[1] = (struct tag){ .kind = T_REG, .sure = 1, .size = 4, .at = 1, .was = J.ecx }; T[2] = (struct tag){ .kind = T_REG, .sure = 1, .size = 4, .at = 2, .was = J.edx };
    static const int bad[] = { SIGSEGV, SIGILL, SIGFPE, SIGBUS, SIGABRT, SIGALRM }; struct sigaction sa = {0};
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK | SA_NODEFER; sa.sa_sigaction = crash; for (int i = 0; i < 6; i++) sigaction(bad[i], &sa, NULL);
    sa.sa_sigaction = trap; sigaction(SIGTRAP, &sa, NULL);
    /* pushf; or dword [esp], 0x100; popf; jmp orig */
    static uint8_t *p; if (!p) p = mmap(NULL, 4096, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    static const uint8_t c[] = { 0x9c, 0x81, 0x0c, 0x24, 0, 1, 0, 0, 0x9d, 0xe9 }; memcpy(p, c, sizeof c);
    uint32_t rel = J.orig - ((uint32_t)(uintptr_t)p + sizeof c + 4); memcpy(p + sizeof c, &rel, 4);
    return (uint32_t)(uintptr_t)p;
}
#endif
