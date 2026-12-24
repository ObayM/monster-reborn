/* Software polygon drawing. The original has 67 copies of one routine (a texture mapped onto a convex polygon,
 * clipped to a rectangle), which only differ in the pixel formats and in what's done with each pixel. */
#include "decomp.h"

#define FIX(v) ((uint32_t)(v) << 20)   /* 12.20 fixed point */
#define INT(v) ((int32_t)(v) >> 20)
#define HALF 0x80000u

struct surface { int32_t unk0, base, pitch, clip[4]; };
struct edge { int32_t x0, y0, x1, y1; };
struct side { struct edge *xy, *uv; int n, i; uint32_t x, u, v, dx, du, dv; };   /* the polygon's left or right side, and where on it we are */
struct span { uint8_t *d; uint32_t src; int32_t pitch, n; uint32_t u, v, du, dv, key, alpha; };

static int step(int i, int dir, int n) { i += dir; return i == n ? 0 : i == -1 ? n - 1 : i; }

static struct edge *edges(int n) { return (struct edge *)(uintptr_t)CALL_CDECL(0x54a1d0, (uint32_t)(n + 1) * sizeof(struct edge)); }

static void collect(struct side *s, const int32_t *xy, const int32_t *uv, int from, int to, int dir, int n) {
    for (int i = from, k = 0; i != to; k++) {
        int j = step(i, dir, n);
        s->xy[k] = (struct edge){ xy[i * 2], xy[i * 2 + 1], xy[j * 2], xy[j * 2 + 1] };
        s->uv[k] = (struct edge){ uv[i * 2], uv[i * 2 + 1], uv[j * 2], uv[j * 2 + 1] };
        i = j;
    }
    s->xy[s->n] = s->xy[s->n - 1];
    s->uv[s->n] = s->uv[s->n - 1];
}

static void slopes(struct side *s, const struct edge *e, const struct edge *t, int extra) {
    int32_t h = e->y1 - e->y0;
    s->dx = (int32_t)FIX(e->x1 - e->x0) / h;
    s->du = (int32_t)FIX(t->x1 - t->x0) / (h + extra);
    s->dv = (int32_t)FIX(t->y1 - t->y0) / (h + extra);
}

static void skip_to(struct side *s, int y, int extra) {
    for (s->i = 1; s->i < s->n && !(s->xy[s->i - 1].y0 <= y && y < s->xy[s->i - 1].y1); s->i++) {}
    const struct edge *e = &s->xy[s->i - 1], *t = &s->uv[s->i - 1];
    slopes(s, e, t, extra);
    s->x = FIX(e->x0) + HALF + (y - e->y0) * s->dx;
    s->u = FIX(t->x0) + HALF + (y - e->y0) * s->du;
    s->v = FIX(t->y0) + HALF + (y - e->y0) * s->dv;
}

static void next_line(struct side *s, int y, int extra, int32_t *u, int32_t *v) {
    const struct edge *e = &s->xy[s->i], *t = &s->uv[s->i];
    if (e->y0 == y) {
        slopes(s, e, t, extra);
        *u = t->x0; *v = t->y0;
        s->x = FIX(e->x0) + HALF; s->u = FIX(*u) + HALF; s->v = FIX(*v) + HALF;
        s->i++;
    } else {
        s->x += s->dx; s->u += s->du; s->v += s->dv;
        *u = INT(s->u); *v = INT(s->v);
    }
}

static uint32_t draw(int src_size, int dst_size, void (*span)(struct span), const struct surface *src, const struct surface *dst, uint32_t key,
                     uint32_t alpha, const int32_t *uv, const int32_t *xy, const int32_t *clip, uint8_t flag, int32_t n) {
    struct side l = { 0 }, r = { 0 };
    int lo = 0, hi = 0, extra = flag != 0;
    if (!clip) clip = dst->clip;

    int32_t minx = xy[0], miny = xy[1], maxx = minx, maxy = miny;
    for (int i = 1; i < n; i++) {
        int32_t x = xy[i * 2], y = xy[i * 2 + 1];
        if (y < miny || (y == miny && x < minx)) { miny = y; minx = x; lo = i; }
        else if (y > maxy || (y == maxy && x > maxx)) { maxy = y; maxx = x; hi = i; }
    }
    miny = xy[lo * 2 + 1]; maxy = xy[hi * 2 + 1];

    int a = step(lo, 1, n), b = step(lo, -1, n);
    int32_t turn = (xy[a * 2 + 1] - miny) * (xy[b * 2] - xy[lo * 2]) - (xy[b * 2 + 1] - miny) * (xy[a * 2] - xy[lo * 2]);
    int dir = turn < 1 ? 1 : -1, first = step(lo, dir, n), last = step(hi, dir, n);
    if (xy[first * 2 + 1] != miny) first = lo;
    if (xy[last * 2 + 1] != maxy) last = hi;
    for (int i = lo; i != last; i = step(i, -dir, n)) l.n++;
    for (int i = first; i != hi; i = step(i, dir, n)) r.n++;
    l.xy = edges(l.n); r.xy = edges(r.n); l.uv = edges(l.n); r.uv = edges(r.n);
    collect(&r, xy, uv, first, hi, dir, n);
    collect(&l, xy, uv, lo, last, -dir, n);

    int32_t y = miny, top = clip[1], bottom = clip[3] - 1;
    uint32_t cl = FIX(clip[0]) + HALF, cr = FIX(clip[2]) - HALF;
    if (bottom >= y && maxy >= top) {
        if (y < top) { skip_to(&l, top - 1, extra); skip_to(&r, top - 1, extra); y = top; }
        if (bottom < maxy) maxy = bottom;
        for (uint32_t row = dst->base + y * dst->pitch; y <= maxy; y++, row += dst->pitch) {
            struct span s = { .pitch = src->pitch, .key = key, .alpha = alpha };
            int32_t u, v, x, end;
            next_line(&l, y, extra, &u, &v);
            s.src = src->base + v * src->pitch + u * src_size;
            next_line(&r, y, extra, &u, &v);
            x = INT(l.x); end = INT(r.x);
            if (x != end) {
                s.du = (int32_t)((r.u & 0xfff00000) - (l.u & 0xfff00000)) / (end - x + extra);
                s.dv = (int32_t)((r.v & 0xfff00000) - (l.v & 0xfff00000)) / (end - x + extra);
            }
            if ((int32_t)l.x > (int32_t)cr || (int32_t)r.x < (int32_t)cl) continue;
            if ((int32_t)l.x < (int32_t)cl) {
                int32_t skip = INT(cl - l.x);
                x = clip[0]; s.u = skip * s.du; s.v = skip * s.dv;
            }
            if ((int32_t)r.x > (int32_t)cr) end = clip[2] - 1;
            s.d = (uint8_t *)(uintptr_t)(row + x * dst_size);
            s.n = end - x + 1;
            if (s.n > 0) span(s);
        }
    }
    CALL_CDECL(0x54a2d0, l.xy); CALL_CDECL(0x54a2d0, r.xy); CALL_CDECL(0x54a2d0, l.uv); CALL_CDECL(0x54a2d0, r.uv);
    return 0;
}

#define SPAN(addr, S, D, ...) \
    static void span_##addr(struct span p) { \
        uint32_t key = p.key, alpha = p.alpha; (void)key; (void)alpha; \
        for (uint8_t *d = p.d; p.n; p.n--, d += D, p.u += p.du, p.v += p.dv) { \
            const uint8_t *s = (const uint8_t *)(uintptr_t)(p.src + INT(p.u) * S + INT(p.v) * p.pitch); \
            __VA_ARGS__; \
        } \
    }
#define POLY(addr, S, D, ...) \
    SPAN(addr, S, D, __VA_ARGS__) \
    GAME_FN(addr, CDECLCALL, uint32_t, Poly_##addr, (uint32_t a1, struct surface *src, uint32_t a3, struct surface *dst, uint32_t key, \
                                                    int32_t *uv, int32_t *xy, int32_t *clip, uint8_t flag, int32_t n)) { \
        return draw(S, D, span_##addr, src, dst, key, 0, uv, xy, clip, flag, n); \
    }
#define POLY_MIX(addr, S, D, ...) \
    SPAN(addr, S, D, __VA_ARGS__) \
    GAME_FN(addr, CDECLCALL, uint32_t, PolyMix_##addr, (uint32_t a1, struct surface *src, uint32_t a3, struct surface *dst, uint32_t key, uint32_t alpha, \
                                                       int32_t *uv, int32_t *xy, int32_t *clip, uint8_t flag, int32_t n)) { \
        return draw(S, D, span_##addr, src, dst, key, alpha, uv, xy, clip, flag, n); \
    }

#define S16 (*(const uint16_t *)s)
#define S32 (*(const uint32_t *)s)
#define D16 (*(uint16_t *)d)
#define D32 (*(uint32_t *)d)
#define OPAQUE16 (S16 != (uint16_t)key)
#define OPAQUE24 ((S32 ^ key) & 0xffffff)
#define OPAQUE32 (S32 != key)

/* tables: colour differences by opacity, two for 16-bit pixels by 4 bits of opacity, a * b / 256 and its counterpart, and one that adjusts opacity */
#define DIFF_TABLE   0x60ef03
#define TABLE_565    0x62ee04
#define TABLE_555    0x82ee04
#define MUL_TABLE    0xa2ee04
#define INV_TABLE    0x5f6e04
#define ALPHA_TABLE  0xa3ed04
#define TAB8(t, i) GAME_VAR(uint8_t, (t) + (i))

static inline void rgb(uint8_t *d, const uint8_t *s) { uint8_t r = s[0], g = s[1], b = s[2]; d[0] = r; d[1] = g; d[2] = b; }
static inline void bgr(uint8_t *d, const uint8_t *s) { uint8_t r = s[0], g = s[1], b = s[2]; d[0] = b; d[1] = g; d[2] = r; }

static inline void mix(uint8_t *d, uint8_t s, uint32_t a) { *d += TAB8(DIFF_TABLE, (a << 9) + s - *d); }
/* channel c first; from and to in the same order, or swapped */
static inline void mix_rgb(uint8_t *d, const uint8_t *s, uint32_t a, int c) { mix(d + c, s[c], a); mix(d + 1, s[1], a); mix(d + 2 - c, s[2 - c], a); }
static inline void mix_bgr(uint8_t *d, const uint8_t *s, uint32_t a, int c) { mix(d + c, s[2 - c], a); mix(d + 1, s[1], a); mix(d + 2 - c, s[c], a); }

static inline uint16_t mix16(uint32_t table, uint16_t s, uint16_t d, uint32_t a) {
    return GAME_VAR(uint16_t, table + ((a ^ 0xf0000) + d) * 2) + GAME_VAR(uint16_t, table + (a + s) * 2);
}
static inline uint8_t mix_part(uint8_t s, uint8_t d, uint8_t a) { return TAB8(MUL_TABLE, s + a) + TAB8(INV_TABLE, d + a); }
static inline uint16_t mix565(uint16_t s, uint16_t d, uint8_t a) {
    uint8_t r = mix_part(s >> 8 & 0xf8, d >> 8 & 0xf8, a) & 0xf8, g = mix_part(s >> 3 & 0xfc, d >> 3 & 0xfc, a) & 0xfc, b = mix_part(s << 3, d << 3, a) >> 3;
    return r << 8 | g << 3 | b;
}
static inline uint16_t mix555(uint16_t s, uint16_t d, uint8_t a) {
    uint8_t r = mix_part(s >> 7 & 0xf8, d >> 7 & 0xf8, a) & 0xf8, g = mix_part(s >> 2 & 0xf8, d >> 2 & 0xf8, a) & 0xf8, b = mix_part(s << 3, d << 3, a) >> 3;
    return r << 7 | g << 2 | b;
}

/* how opaque a pixel is: from its own alpha and the polygon's */
#define ALPHA_OF(own) TAB8(MUL_TABLE, ((own) << 8) + alpha)
#define ALPHA TAB8(ALPHA_TABLE, alpha)

POLY_MIX(0x424fc0, 4, 2, if (OPAQUE16) D16 = mix16(TABLE_555, S16, D16, (TAB8(MUL_TABLE, (s[2] << 4) + (alpha << 8)) & 0xf0) << 12))
POLY_MIX(0x425ca0, 4, 3, if (OPAQUE24) mix_rgb(d, s, ALPHA_OF(s[3]), 2))
POLY_MIX(0x4269c0, 4, 3, if (OPAQUE24) mix_rgb(d, s, ALPHA_OF(s[3]), 0))
POLY_MIX(0x4276f0, 4, 4, if (OPAQUE24) { mix_rgb(d, s, ALPHA_OF(s[3]), 2); d[3] = 0; })
POLY_MIX(0x428420, 4, 4, if (OPAQUE24) { mix_rgb(d, s, ALPHA_OF(s[3]), 0); d[3] = 0; })
POLY_MIX(0x429150, 2, 4, if (OPAQUE16) D16 = mix565(S16, D16, ALPHA))
POLY_MIX(0x429f10, 2, 4, if (OPAQUE16) D16 = mix555(S16, D16, ALPHA))
POLY_MIX(0x42acd0, 3, 4, if (OPAQUE24) { mix_rgb(d, s, ALPHA, 2); d[3] = 0xff; })
POLY_MIX(0x42ba20, 3, 4, if (OPAQUE24) { mix_bgr(d, s, ALPHA, 2); d[3] = 0xff; })
POLY_MIX(0x42c770, 4, 4, if (OPAQUE32) { mix_rgb(d, s, ALPHA, 2); d[3] = 0xff; })
POLY_MIX(0x42d4c0, 4, 4, if (OPAQUE32) { mix_bgr(d, s, ALPHA, 2); d[3] = 0xff; })
POLY_MIX(0x42e210, 3, 4, if (OPAQUE24) { mix_bgr(d, s, ALPHA, 0); d[3] = 0xff; })
POLY_MIX(0x42ef60, 3, 4, if (OPAQUE24) { mix_rgb(d, s, ALPHA, 0); d[3] = 0xff; })
POLY_MIX(0x42fcb0, 4, 4, if (OPAQUE32) { mix_bgr(d, s, ALPHA, 0); d[3] = 0xff; })
POLY_MIX(0x430a00, 4, 4, if (OPAQUE32) { mix_rgb(d, s, ALPHA, 0); d[3] = 0xff; })
POLY_MIX(0x431750, 2, 2, if (OPAQUE16 && D16 != S16) D16 = mix16(TABLE_565, S16, D16, (alpha & 0xf0) << 12))
POLY_MIX(0x432450, 2, 2, if (OPAQUE16 && D16 != S16) D16 = mix16(TABLE_555, S16, D16, (alpha & 0xf0) << 12))
POLY_MIX(0x433150, 3, 3, if (OPAQUE24) mix_rgb(d, s, alpha, 2))
/* the original gets the table index wrong here: it doubles the old colour and never looks at the opacity */
POLY_MIX(0x433e50, 3, 3, if (OPAQUE24) for (int i = 0; i < 3; i++) d[i] += TAB8(DIFF_TABLE, s[i] - d[i] * 2))
POLY_MIX(0x434b40, 4, 4, if (OPAQUE32) { mix_rgb(d, s, alpha, 2); d[3] = 0; })
POLY_MIX(0x435880, 4, 4, if (OPAQUE32) { mix_rgb(d, s, alpha, 0); d[3] = 0; })
POLY_MIX(0x4365c0, 4, 4, if (OPAQUE16) D16 = mix565(S16, D16, ALPHA_OF(s[2] << 4)))
POLY_MIX(0x437360, 4, 4, if (OPAQUE16) D16 = mix555(S16, D16, ALPHA_OF(s[2] << 4)))
POLY_MIX(0x438100, 4, 4, if (OPAQUE24) { mix_rgb(d, s, ALPHA_OF(s[3]), 2); d[3] = 0xff; })
POLY_MIX(0x438e30, 4, 4, if (OPAQUE24) { mix_rgb(d, s, ALPHA_OF(s[3]), 0); d[3] = 0xff; })

POLY(0x520e00, 4, 2, D16 = mix16(TABLE_555, S16, D16, s[2] << 16))
POLY(0x521ae0, 4, 3, mix_rgb(d, s, s[3], 2))
POLY(0x5227e0, 4, 3, mix_rgb(d, s, s[3], 0))
POLY(0x5234e0, 4, 4, mix_rgb(d, s, s[3], 2); d[3] = 0)
POLY(0x5241e0, 4, 4, mix_rgb(d, s, s[3], 0); d[3] = 0)
POLY(0x524ee0, 2, 4, if (OPAQUE16) { D16 = S16; d[2] = 0xf; })
POLY(0x525b70, 3, 4, if (OPAQUE24) { rgb(d, s); d[3] = 0xff; })
POLY(0x526840, 3, 4, if (OPAQUE24) { bgr(d, s); d[3] = 0xff; })
POLY(0x527510, 4, 4, if (OPAQUE32) { rgb(d, s); d[3] = 0xff; })
POLY(0x5281f0, 4, 4, if (OPAQUE32) { bgr(d, s); d[3] = 0xff; })
POLY(0x528ed0, 3, 4, if (OPAQUE24) { bgr(d, s); d[3] = 0xff; })
POLY(0x529ba0, 3, 4, if (OPAQUE24) { rgb(d, s); d[3] = 0xff; })
POLY(0x52a870, 4, 4, if (OPAQUE32) { bgr(d, s); d[3] = 0xff; })
POLY(0x52b550, 4, 4, if (OPAQUE32) { rgb(d, s); d[3] = 0xff; })
POLY(0x52c230, 2, 2, if (OPAQUE16) D16 = S16)
POLY(0x52cf10, 3, 3, if (OPAQUE24) rgb(d, s))
POLY(0x52dbd0, 3, 3, if (OPAQUE24) rgb(d, s))
POLY(0x52e890, 4, 4, if (OPAQUE32) D32 = S32)
POLY(0x52f570, 4, 4, if (OPAQUE16) { D16 = S16; d[2] = s[2]; })
POLY(0x530220, 4, 4, if (OPAQUE24) D32 = S32)
POLY(0x530ee0, 4, 2, D16 = S16)
POLY(0x531ba0, 4, 2, D16 = S16 & 0x7fff)
POLY(0x532860, 4, 3, rgb(d, s))
POLY(0x5334f0, 4, 3, rgb(d, s))
POLY(0x534180, 4, 4, rgb(d, s); d[3] = 0)
POLY(0x534e40, 4, 4, rgb(d, s); d[3] = 0)
POLY(0x535b00, 2, 4, D16 = S16; d[2] = 0xf)
POLY(0x5367b0, 3, 4, rgb(d, s); d[3] = 0xff)
POLY(0x537460, 3, 4, bgr(d, s); d[3] = 0xff)
POLY(0x538110, 4, 4, rgb(d, s); d[3] = 0xff)
POLY(0x538dd0, 4, 4, bgr(d, s); d[3] = 0xff)
POLY(0x539a90, 3, 4, bgr(d, s); d[3] = 0xff)
POLY(0x53a740, 3, 4, rgb(d, s); d[3] = 0xff)
POLY(0x53b3f0, 4, 4, bgr(d, s); d[3] = 0xff)
POLY(0x53c0b0, 4, 4, rgb(d, s); d[3] = 0xff)
POLY(0x53cd70, 2, 2, D16 = S16)
POLY(0x53da20, 3, 3, rgb(d, s))
POLY(0x53e6c0, 3, 3, rgb(d, s))
POLY(0x53f360, 4, 4, D32 = S32)
POLY(0x540010, 4, 4, D16 = S16; d[2] = s[2])

/* any surface onto any other: locks both, and picks the routine for their pixel formats. 0 when drawn, 1 if one can't be locked,
 * 2 if there's no routine for the two formats */
struct object { uint32_t vtable, unk4, unk8; struct surface s; uint8_t unk28[0x4c]; uint32_t format; };
_Static_assert(offsetof(struct object, s) == 0xc && offsetof(struct object, format) == 0x74, "object");

enum { RGB565 = 3, RGB555, RGB24, BGR24, RGB32, BGR32, ALPHA565 = 10, ALPHA555, RGBA32, BGRA32 };
struct routine { uint8_t dst, src; uint32_t fn, copy_key; };
static const struct routine copies[] = {
    { RGB555, ALPHA555, 0x520e00 }, { RGB24, RGBA32, 0x521ae0 }, { BGR24, BGRA32, 0x5227e0 }, { RGB32, RGBA32, 0x5234e0 }, { BGR32, BGRA32, 0x5241e0 },
    { ALPHA565, RGB565, 0x524ee0 }, { ALPHA555, RGB555, 0x524ee0 },
    { RGBA32, RGB24, 0x525b70, 0x4b1720 }, { RGBA32, BGR24, 0x526840, 0x4b1740 }, { RGBA32, RGB32, 0x527510 }, { RGBA32, BGR32, 0x5281f0 },
    { BGRA32, RGB24, 0x528ed0, 0x4b1720 }, { BGRA32, BGR24, 0x529ba0, 0x4b1740 }, { BGRA32, RGB32, 0x52a870 }, { BGRA32, BGR32, 0x52b550 },
    { RGB565, RGB565, 0x52c230 }, { RGB555, RGB555, 0x52c230 }, { RGB24, RGB24, 0x52cf10, 0x4b1720 }, { BGR24, BGR24, 0x52dbd0, 0x4b1740 },
    { RGB32, RGB32, 0x52e890 }, { BGR32, BGR32, 0x52e890 }, { ALPHA565, ALPHA565, 0x52f570, 0x4b1700 }, { ALPHA555, ALPHA555, 0x52f570 },
    { RGBA32, RGBA32, 0x530220 }, { BGRA32, BGRA32, 0x530220 }, { 0 }
};
static const struct routine mixes[] = {
    { RGB555, ALPHA555, 0x424fc0 }, { RGB24, RGBA32, 0x425ca0 }, { BGR24, BGRA32, 0x4269c0 }, { RGB32, RGBA32, 0x4276f0 }, { BGR32, BGRA32, 0x428420 },
    { ALPHA565, RGB565, 0x429150 }, { ALPHA555, RGB555, 0x429f10 },
    { RGBA32, RGB24, 0x42acd0 }, { RGBA32, BGR24, 0x42ba20 }, { RGBA32, RGB32, 0x42c770 }, { RGBA32, BGR32, 0x42d4c0 },
    { BGRA32, RGB24, 0x42e210 }, { BGRA32, BGR24, 0x42ef60 }, { BGRA32, RGB32, 0x42fcb0 }, { BGRA32, BGR32, 0x430a00 },
    { RGB565, RGB565, 0x431750 }, { RGB555, RGB555, 0x432450 }, { RGB24, RGB24, 0x433150 }, { BGR24, BGR24, 0x433e50 },
    { RGB32, RGB32, 0x434b40 }, { BGR32, BGR32, 0x435880 }, { ALPHA565, ALPHA565, 0x4365c0 }, { ALPHA555, ALPHA555, 0x437360 },
    { RGBA32, RGBA32, 0x438100 }, { BGRA32, BGRA32, 0x438e30 }, { 0 }
};
static const struct routine *find(const struct routine *r, const struct object *dst, const struct object *src) {
    while (r->fn && (r->dst != dst->format || r->src != src->format)) r++;
    return r;
}
static int lock(struct object *dst, struct object *src) {
    if (CALL_THIS(0x4ac200, dst)) return 0;
    if (!CALL_THIS(0x4ac200, src)) return 1;
    CALL_THIS(0x4ac2b0, dst);
    return 0;
}
static uint32_t unlock(struct object *dst, struct object *src, uint32_t result) { CALL_THIS(0x4ac2b0, src); CALL_THIS(0x4ac2b0, dst); return result; }
static uint32_t color_key(struct object *src) { return CALL_THIS(GAME_VAR(uint32_t, src->vtable + 0x74), src); }

GAME_FN(0x4cbde0, THISCALL, uint16_t *, Pixel565_Mix, (uint16_t *d, const uint8_t *s)) {
    *d = mix16(TABLE_565, S16, *d, s[2] << 16);
    return d;
}
SPAN(copy_565, 4, 2, CALL_THIS(0x4cbde0, d, s))
GAME_FN(0x51ebd0, THISCALL, uint32_t, Surface_DrawPolygon, (struct object *dst, struct object *src, int32_t *uv, int32_t *xy, int32_t *clip, uint8_t flag, int32_t n)) {
    if (!lock(dst, src)) return 1;
    const struct routine *r = find(copies, dst, src);
    if (dst->format == RGB565 && src->format == ALPHA565) draw(4, 2, span_copy_565, &src->s, &dst->s, 0, 0, uv, xy, clip, flag, n);
    else if (r->fn) {
        uint32_t key = r - copies < 5 ? 0 : color_key(src), copy = key;
        if (r->copy_key) CALL_THIS(r->copy_key, &copy, &key);
        CALL_CDECL(r->fn, 0, &src->s, 0, &dst->s, copy, uv, xy, clip, flag, n);
    } else if (dst->format != src->format) return unlock(dst, src, 2);
    return unlock(dst, src, 0);
}

SPAN(mix_565, 4, 2, CALL_THIS(0x439b60, p.key, d, s))
GAME_FN(0x422e30, CDECLCALL, uint32_t, Surface_MixPolygon, (struct object *dst, struct object *src, int32_t alpha, int32_t *uv, int32_t *xy, int32_t *clip, uint8_t flag, int32_t n)) {
    if (alpha >= 256) return CALL_THIS(0x51ebd0, dst, src, uv, xy, clip, flag, n);
    if (!lock(dst, src)) return 1;
    const struct routine *r = find(mixes, dst, src);
    alpha &= 0xff;
    if (dst->format == RGB565 && src->format == ALPHA565) {
        struct { uint16_t key; uint8_t unk2; uint32_t alpha; } how = { color_key(src), 0xf, alpha };
        draw(4, 2, span_mix_565, &src->s, &dst->s, (uint32_t)(uintptr_t)&how, 0, uv, xy, clip, flag, n);
    } else if (r->fn) CALL_CDECL(r->fn, 0, &src->s, 0, &dst->s, color_key(src), alpha, uv, xy, clip, flag, n);
    else if (dst->format != src->format) return unlock(dst, src, 2);
    return unlock(dst, src, 0);
}
