/* Copying pictures onto each other, one to one or stretched. The original has 243 copies of one routine: 17 things to do with
 * a pixel, times the pixel formats. */
#include "../pixels.h"

struct Rect { int left, top, right, bottom; };

/* Output of Blit_ClipSetup, kept on the caller's stack. When scaled, each axis walks the source with
 * a DDA: per destination pixel it adds rem to err, steps one extra source pixel (and subtracts den)
 * once err reaches 0, then steps `step` source pixels. */
struct BlitSetup {
    uint8_t unscaled;   /* 1: 1:1 copy, DDA fields unused */
    struct Rect src, dst, clip;
    int x_err, x_rem, x_den, x_step;
    int y_err, y_rem, y_den, y_step;
};
_Static_assert(sizeof(struct BlitSetup) == 0x54, "BlitSetup layout");

/* Clips a blit of src_rect (default: all of src) to clip (default: all of dst) at (x, y), scaling it
 * to size if given. Returns 1 when nothing is left to draw, else 0 with the result in out. */
GAME_FN(0x547180, CDECLCALL, int, Blit_ClipSetup, (const struct surface *dst, const struct surface *src, int x, int y,
        struct BlitSetup *out, const struct Rect *src_rect, const int *size, const struct Rect *clip_rect)) {
    struct Rect s = *(src_rect ? src_rect : (const struct Rect *)src->clip);
    int src_w = s.right - s.left, src_h = s.bottom - s.top;
    int w = size ? size[0] : src_w, h = size ? size[1] : src_h;
    struct Rect d = { x, y, x + w, y + h };
    struct Rect c = *(clip_rect ? clip_rect : (const struct Rect *)dst->clip);
    const struct Rect *b = (const struct Rect *)dst->clip;
    if (c.left < b->left) c.left = b->left;
    if (c.top < b->top) c.top = b->top;
    if (c.right > b->right) c.right = b->right;
    if (c.bottom > b->bottom) c.bottom = b->bottom;

    if (src_w == w && src_h == h) {
        out->unscaled = 1;
        if (c.left - x > 0) { d.left = c.left; s.left += c.left - x; }
        if (c.top - y > 0) { d.top = c.top; s.top += c.top - y; }
        int over = d.right - c.right;
        if (over > 0) { d.right = c.right; s.right -= over; }
        over = d.bottom - c.bottom;
        if (over > 0) { d.bottom = c.bottom; s.bottom -= over; }
        if (s.left >= s.right || s.top >= s.bottom) return 1;
    } else {
        out->unscaled = 0;
        if (w == 0 || h == 0) return 1;
        int x_err = -w, y_err = -h;
        if (c.left - d.left > 0) {
            x_err += (c.left - d.left) * src_w;
            if (x_err > 0) { int n = x_err / w + 1; s.left += n; x_err -= n * w; }
            d.left = c.left;
        }
        if (c.top - d.top > 0) {
            y_err += (c.top - d.top) * src_h;
            if (y_err > 0) { int n = y_err / h + 1; s.top += n; y_err -= n * h; }
            d.top = c.top;
        }
        if (d.right - c.right > 0) d.right = c.right;
        if (d.bottom - c.bottom > 0) d.bottom = c.bottom;
        if (s.left >= s.right || s.top >= s.bottom || d.left >= d.right || d.top >= d.bottom) return 1;
        out->x_den = w;
        out->y_den = h;
        out->x_step = src_w / w;
        out->x_rem = src_w - out->x_step * w;
        out->x_err = x_err - 1;
        out->y_err = y_err - 1;
        out->y_step = src_h / h;
        out->y_rem = src_h - out->y_step * h;
    }
    out->src = s;
    out->dst = d;
    out->clip = c;
    return 0;
}

/* what a routine does with each pixel, with a colour that's left out (KEY) and an opacity (LEVEL) or a 16x16 pattern of them (PATTERN) */
enum { COPY, COLOR_ONLY, MIX, MIX2, OWN_ALPHA, ALPHA_FROM_TABLE, ADD, SUB, OP = 15, KEY = 16, LEVEL = 32, PATTERN = 64 };
struct how { uint32_t key, alpha, alpha2; const uint8_t *table; };

#define MUL(a, b) TAB8(MUL_TABLE, ((uint32_t)(a) << 8) + (b))
#define INLINE static inline __attribute__((always_inline))

INLINE int is_key(int S, const uint8_t *s, uint32_t key) {
    if (is_16bit(S)) return !OPAQUE16;
    return S == RGB32 || S == BGR32 ? !OPAQUE32 : !OPAQUE24;
}

INLINE void copy_color(int S, int D, uint8_t *d, const uint8_t *s) {
    if (is_16bit(S) && is_16bit(D) && is_555(S) == is_555(D) && has_alpha(S) <= has_alpha(D)) D16 = S16;
    else set_color(D, d, get_color(S, s));
}

/* both sides scaled by an opacity of their own and added up */
INLINE void add_parts(int S, int D, uint8_t *d, const uint8_t *s, uint32_t a, uint32_t b) {
    struct color x = get_color(S, s), y = get_color(D, d);
    x.r = TAB8(MUL_TABLE, a + x.r) + TAB8(MUL_TABLE, b + y.r);
    x.g = TAB8(MUL_TABLE, a + x.g) + TAB8(MUL_TABLE, b + y.g);
    x.b = TAB8(MUL_TABLE, a + x.b) + TAB8(MUL_TABLE, b + y.b);
    set_color(D, d, x);
}

INLINE uint16_t scale_16bit(int format, uint16_t p, uint32_t alpha) {
    return GAME_VAR(uint16_t, (format == RGB565 ? TABLE_565 : TABLE_555) + (((alpha & 0xf0) << 12) + p) * 2);
}

INLINE void mix_pixel(int S, int D, uint8_t *d, const uint8_t *s, uint32_t alpha) {
    if (D == RGB565 || D == RGB555) {
        if (has_alpha(S)) alpha = MUL(alpha, s[2] << 4);
        else if (D16 == S16) return;
        D16 = mix16(D == RGB565 ? TABLE_565 : TABLE_555, S16, D16, (alpha & 0xf0) << 12);
        return;
    }
    if (has_alpha(S)) alpha = MUL(is_16bit(S) ? s[2] << 4 : s[3], alpha);
    if (D == ALPHA565) D16 = mix565(S16, D16, alpha);
    else if (D == ALPHA555) D16 = mix555(S16, D16, alpha);
    /* the same slip as in the polygons: the old colour twice, and no opacity */
    else if (S == BGR24) for (int i = 0; i < 3; i++) d[i] += TAB8(DIFF_TABLE, s[i] - d[i] * 2);
    else mix_rgb(d, s, alpha, 0);
}

INLINE void mix2_pixel(int S, int D, uint8_t *d, const uint8_t *s, uint32_t a, uint32_t b) {
    if (D == RGB565 || D == RGB555) {
        if (has_alpha(S)) a = MUL(a, s[2] << 4), b = MUL(b, 0xf0);
        D16 = scale_16bit(D, S16, a) + scale_16bit(D, D16, b);
    } else if (is_16bit(D)) add_parts(S, D, d, s, MUL(s[2] << 4, a), MUL(d[2] << 4, b));
    else add_parts(S, D, d, s, (has_alpha(S) ? MUL(s[3], a) : a) << 8, (has_alpha(D) ? MUL(d[3], b) : has_alpha(S) ? TAB8(ALPHA_TABLE, b) : b) << 8);
}

/* by the source's own opacity. When the destination has one too, the result's is worked out and both colours count by their share of it */
INLINE void own_alpha_pixel(int S, int D, uint8_t *d, const uint8_t *s) {
    if (!has_alpha(D)) {
        if (is_16bit(D)) D16 = mix16(D == RGB565 ? TABLE_565 : TABLE_555, S16, D16, s[2] << 16);
        else mix_rgb(d, s, s[3], 0);
        return;
    }
    int full = is_16bit(D) ? 0xf0 : 0xff, a = get_alpha(S, s), b = TAB8(MUL_TABLE, (get_alpha(D, d) << 8) + full - a), all = a + b;
    if (is_16bit(D)) {
        uint32_t t = D == ALPHA565 ? TABLE_565 : TABLE_555;
        d[2] = (uint8_t)all >> 4;
        if (all) D16 = GAME_VAR(uint16_t, t + ((b * 15 / all & 0xff) << 16) * 2 + D16 * 2) + GAME_VAR(uint16_t, t + ((a * 15 / all & 0xff) << 16) * 2 + S16 * 2);
    } else {
        d[3] = all ? 0xff : 0;
        if (all) add_parts(S, D, d, s, a * 255 / all << 8, b * 255 / all << 8);
    }
}

INLINE uint8_t plus(uint8_t d, uint8_t s) { return d + s > 255 ? 255 : d + s; }
INLINE uint8_t minus(uint8_t d, uint8_t s) { return d > s ? d - s : 0; }
INLINE struct color add_colors(int op, struct color d, struct color s) {
    if ((op & OP) == ADD) return (struct color){ plus(d.r, s.r), plus(d.g, s.g), plus(d.b, s.b) };
    return (struct color){ minus(d.r, s.r), minus(d.g, s.g), minus(d.b, s.b) };
}

/* one or two 555 pixels at once: all bits set in the parts that overflow */
INLINE uint32_t full_parts(uint32_t a, uint32_t b) { return ((((a ^ b) & 0x7bde7bde) + (a & b) * 2) >> 5 & 0x4210421) + 0x3def3def ^ 0x3def3def; }
INLINE uint32_t add_555(int op, uint32_t d, uint32_t s) {
    uint32_t full = full_parts((op & OP) == ADD ? d : ~d, s);
    return (op & OP) == ADD ? s - full + d | full : (full | d) - (full | s);
}

INLINE void add_pixel(int op, int S, int D, uint8_t *d, const uint8_t *s, uint32_t alpha) {
    if (D == RGB565 || D == RGB555) {
        uint16_t p = S16;
        if (op & LEVEL && has_alpha(S)) {
            struct color c = get_color(S, s);
            p = pack(D, (struct color){ MUL(alpha, c.r), MUL(alpha, c.g), MUL(alpha, c.b) });
        } else if (op & LEVEL) p = scale_16bit(D, p, alpha);
        if (has_alpha(S)) p = scale_16bit(D, p, s[2] << 4);
        if (D == RGB555) D16 = add_555(op, D16, p);
        else D16 = pack(D, add_colors(op, unpack(D, D16), unpack(D, p)));
        return;
    }
    struct color c = get_color(S, s);
    int own = has_alpha(S) && !has_alpha(D);
    if (op & LEVEL) {
        c = (struct color){ MUL(alpha, c.r), MUL(alpha, c.g), MUL(alpha, c.b) };
        if (is_16bit(D)) c = unpack(D, pack(D, c));
        else if (own && op & KEY) c = (struct color){ MUL(0xff, c.r), MUL(0xff, c.g), MUL(0xff, c.b) };
        else if (own) c = (struct color){ TAB8(ALPHA_TABLE, c.r), TAB8(ALPHA_TABLE, c.g), TAB8(ALPHA_TABLE, c.b) };
    } else if (own) c = (struct color){ MUL(s[3], c.r), MUL(s[3], c.g), MUL(s[3], c.b) };
    if ((op & OP) == SUB && D == BGR32 && own) {   /* the original mixes up red and blue here */
        c = (struct color){ c.b, c.g, c.r };
        d[3] = 0;
    }
    if (S == D && (D == RGB32 || D == BGR32) && !(op & LEVEL)) d[3] = (op & OP) == ADD ? d[3] + s[3] : d[3] - s[3];
    set_color(D, d, add_colors(op, get_color(D, d), c));
}

/* without a colour to leave out and not stretched, 16-bit pixels go two at a time. It shows in the top bits of 555 ones, and there's a second opacity for it */
INLINE int in_pairs(int op, int D, int S) { return (op & OP) >= ADD && !(op & KEY) && D == S && D <= RGB555; }
INLINE void add_pair(int op, int D, uint8_t *d, const uint8_t *s, uint32_t alpha) {
    if (D == RGB565) {
        add_pixel(op, D, D, d, s, alpha);
        add_pixel(op, D, D, d + 2, s + 2, alpha);
    } else if (op & LEVEL) D32 = add_555(op, D32, scale_16bit(D, S32 >> 16, alpha) << 16 | scale_16bit(D, S16, alpha));
    else D32 = add_555(op, D32, S32);
}

INLINE void pixel(int op, int S, int D, uint8_t *d, const uint8_t *s, const struct how *h, uint32_t alpha) {
    if (op & KEY && is_key(S, s, h->key)) return;
    switch (op & OP) {
    case COPY:
        if (D == S && D >= RGB32 && !is_16bit(D)) { D32 = S32; return; }
        copy_color(S, D, d, s);
        if (is_16bit(D) && has_alpha(D)) d[2] = S == D ? s[2] : get_alpha(S, s) >> 4;
        else if (has_alpha(D)) d[3] = get_alpha(S, s);
        else if (D == RGB32 || D == BGR32) d[3] = 0;
        return;
    case COLOR_ONLY: copy_color(S, D, d, s); return;
    case MIX: mix_pixel(S, D, d, s, alpha); break;
    case MIX2: mix2_pixel(S, D, d, s, alpha, h->alpha2); break;
    case OWN_ALPHA: own_alpha_pixel(S, D, d, s); if (has_alpha(D)) return; break;
    case ALPHA_FROM_TABLE: if (is_16bit(D)) d[2] = h->table[get_color(S, s).b] >> 4; else d[3] = h->table[get_color(S, s).b]; return;
    default: add_pixel(op, S, D, d, s, alpha); break;
    }
    if ((op & OP) < ADD && (D == RGB32 || D == BGR32)) d[3] = 0;
    else if (D == RGBA32 || D == BGRA32) d[3] = 0xff;
}

#define DRAW_ARGS const struct surface *src, const struct surface *dst, struct how how, int x, int y, const struct Rect *from, const int *size, const struct Rect *clip
typedef uint32_t draw_fn(DRAW_ARGS);

INLINE uint32_t blit(int op, int D, int S, DRAW_ARGS) {
    struct BlitSetup b;
    if (Blit_ClipSetup(dst, src, x, y, &b, from, size, clip)) return 1;
    int w = b.dst.right - b.dst.left, h = b.dst.bottom - b.dst.top, sx, sy = b.src.top, y_err = b.y_err;
    for (int row = 0; row < h; row++) {
        if (!b.unscaled && (y_err += b.y_rem) >= 0) { sy++; y_err -= b.y_den; }
        const uint8_t *line = (const uint8_t *)(uintptr_t)(src->base + sy * src->pitch);
        uint8_t *d = (uint8_t *)(uintptr_t)(dst->base + (b.dst.top + row) * dst->pitch + b.dst.left * pixel_size(D));
        sx = b.src.left;
        for (int i = 0, x_err = b.x_err; i < w; i++, d += pixel_size(D)) {
            if (!b.unscaled && (x_err += b.x_rem) >= 0) { sx++; x_err -= b.x_den; }
            if (in_pairs(op, D, S) && b.unscaled && !((b.dst.left + i) & 1) && i + 1 < w) {
                add_pair(op, D, d, line + sx * 2, how.alpha2);
                i++; sx += 2; d += 2;
                continue;
            }
            uint32_t alpha = op & PATTERN ? how.table[(sy & 15) << 4 | (sx & 15)] : how.alpha;
            pixel(op, S, D, d, line + sx * pixel_size(S), &how, alpha);
            sx += b.unscaled ? 1 : b.x_step;
        }
        sy += b.unscaled ? 1 : b.y_step;
    }
    return 0;
}

/* all routines, for the functions at the end to choose from */
struct routine { int op, dst, src; draw_fn *draw; };
#define ROUTINE(name, op, D, S) \
    static uint32_t name(DRAW_ARGS) { return blit(op, D, S, src, dst, how, x, y, from, size, clip); } \
    static const struct routine routine_##name __attribute__((used, section("blit_routines"), aligned(4))) = { op, D, S, name };
#define BLIT(addr, op, D, S, params, ...) \
    ROUTINE(draw_##addr, op, D, S) \
    GAME_FN(addr, CDECLCALL, uint32_t, Blit_##addr, (uint32_t a1, struct surface *src, uint32_t a3, struct surface *dst, BLIT_ARGS params, \
                                                    int32_t x, int32_t y, struct Rect *from, int *size, struct Rect *clip)) { \
        return draw_##addr(src, dst, (struct how){ __VA_ARGS__ }, x, y, from, size, clip); \
    }
#define BLIT_ARGS(...) __VA_ARGS__

#define BLIT_COPY(addr, D, S) BLIT(addr, COPY, D, S, (uint32_t p5), 0)
BLIT_COPY(0x4ad0e0, ALPHA555, RGBA32)
BLIT_COPY(0x4ad580, BGRA32, RGBA32)
BLIT_COPY(0x4b4170, BGR24, RGB555)
BLIT_COPY(0x4b4580, RGB32, RGB555)
BLIT_COPY(0x4b49b0, BGR32, RGB555)
BLIT_COPY(0x4b4de0, ALPHA555, RGB555)
BLIT_COPY(0x4b50c0, RGB565, RGB24)
BLIT_COPY(0x4b5500, RGB555, RGB24)
BLIT_COPY(0x4b5930, RGB24, RGB24)
BLIT_COPY(0x4b5c70, BGR24, RGB24)
BLIT_COPY(0x4b5fe0, RGB32, RGB24)
BLIT_COPY(0x4b63c0, BGR32, RGB24)
BLIT_COPY(0x4b6790, RGBA32, RGB24)
BLIT_COPY(0x4b6b70, RGB565, BGR24)
BLIT_COPY(0x4b6fb0, RGB555, BGR24)
BLIT_COPY(0x4b73e0, RGB24, BGR24)
BLIT_COPY(0x4b7750, BGR24, BGR24)
BLIT_COPY(0x4b7a90, RGB32, BGR24)
BLIT_COPY(0x4b7e70, BGR32, BGR24)
BLIT_COPY(0x4b8240, RGBA32, BGR24)
BLIT_COPY(0x4b8620, BGRA32, BGR24)
BLIT_COPY(0x4b89f0, RGB24, RGB32)
BLIT_COPY(0x4b8d40, BGR24, RGB32)
BLIT_COPY(0x4b9090, RGBA32, RGB32)
BLIT_COPY(0x4b9470, RGB565, BGR32)
BLIT_COPY(0x4b98a0, RGB555, BGR32)
BLIT_COPY(0x4b9cd0, RGB24, BGR32)
BLIT_COPY(0x4ba020, RGB32, RGB32)
BLIT_COPY(0x4ba2c0, RGBA32, BGR32)
BLIT_COPY(0x4ba6a0, BGRA32, BGR32)
BLIT_COPY(0x4baa70, RGB565, ALPHA565)
BLIT_COPY(0x4baed0, RGB555, ALPHA565)
BLIT_COPY(0x4bb330, RGB24, ALPHA565)
BLIT_COPY(0x4bb740, BGR24, ALPHA565)
BLIT_COPY(0x4bbb50, RGB32, ALPHA565)
BLIT_COPY(0x4bbf70, BGR32, ALPHA565)
BLIT_COPY(0x4bc390, ALPHA555, ALPHA565)
BLIT_COPY(0x4bc870, RGBA32, ALPHA565)
BLIT_COPY(0x4bcd00, BGRA32, ALPHA565)
BLIT_COPY(0x4bd1a0, RGB565, ALPHA555)
BLIT_COPY(0x4bd600, RGB555, ALPHA555)
BLIT_COPY(0x4bda60, RGB24, ALPHA555)
BLIT_COPY(0x4bde70, BGR24, ALPHA555)
BLIT_COPY(0x4be280, RGB32, ALPHA555)
BLIT_COPY(0x4be6b0, BGR32, ALPHA555)
BLIT_COPY(0x4beae0, ALPHA565, ALPHA555)
BLIT_COPY(0x4bf0d0, ALPHA565, ALPHA565)
BLIT_COPY(0x4bf3d0, RGBA32, ALPHA555)
BLIT_COPY(0x4bf860, BGRA32, ALPHA555)
BLIT_COPY(0x4bfd00, RGB565, RGB32)
BLIT_COPY(0x4c0130, RGB555, RGB32)
BLIT_COPY(0x4c0560, RGB32, RGBA32)
BLIT_COPY(0x4c0940, BGR32, RGB32)
BLIT_COPY(0x4c0d10, ALPHA565, RGBA32)
BLIT_COPY(0x4c11b0, BGR24, BGR32)
BLIT_COPY(0x4c1500, RGB32, BGR32)
BLIT_COPY(0x4c18e0, BGR32, BGRA32)
BLIT_COPY(0x4c1cb0, ALPHA565, BGRA32)
BLIT_COPY(0x4c2160, ALPHA555, BGRA32)
BLIT_COPY(0x4c2610, RGBA32, BGRA32)
BLIT_COPY(0x4c6870, ALPHA565, RGB32)
BLIT_COPY(0x4c6cb0, ALPHA555, RGB32)
BLIT_COPY(0x4c70f0, BGRA32, RGB32)

#define BLIT_KEYED(addr, D, S) BLIT(addr, COPY | KEY, D, S, (uint32_t key), .key = key)
BLIT_KEYED(0x4c2cc0, BGR32, BGRA32)
BLIT_KEYED(0x4c3100, ALPHA565, RGB565)
BLIT_KEYED(0x4c3440, RGBA32, RGB24)
BLIT_KEYED(0x4c3880, RGBA32, BGR24)
BLIT_KEYED(0x4c3ca0, RGBA32, RGB32)
BLIT_KEYED(0x4c4060, RGBA32, BGR32)
BLIT_KEYED(0x4c4420, BGRA32, RGB24)
BLIT_KEYED(0x4c4870, BGRA32, BGR24)
BLIT_KEYED(0x4c4ca0, BGRA32, RGB32)
BLIT_KEYED(0x4c5060, BGRA32, BGR32)
BLIT_KEYED(0x4c5430, RGB565, RGB565)
BLIT_KEYED(0x4c5720, RGB24, RGB24)
BLIT_KEYED(0x4c5b00, BGR24, BGR24)
BLIT_KEYED(0x4c5ee0, RGB32, RGB32)
BLIT_KEYED(0x4c61b0, ALPHA565, ALPHA565)
BLIT_KEYED(0x4c6520, RGBA32, RGBA32)

#define BLIT_MIX(addr, D, S) BLIT(addr, MIX, D, S, (uint32_t alpha), .alpha = alpha)
BLIT_MIX(0x4ced40, RGB24, RGBA32)
BLIT_MIX(0x4cf420, BGR24, BGRA32)
BLIT_MIX(0x4cfb00, RGB32, RGBA32)
BLIT_MIX(0x4d0180, BGR32, BGRA32)
BLIT_MIX(0x4d0800, RGB565, RGB565)
BLIT_MIX(0x4d0d30, RGB555, RGB555)
BLIT_MIX(0x4d1260, RGB24, RGB24)
BLIT_MIX(0x4d18c0, BGR24, BGR24)
BLIT_MIX(0x4d1f80, RGB32, RGB32)
BLIT_MIX(0x4d2630, BGR32, BGR32)
BLIT_MIX(0x4d2cd0, ALPHA565, ALPHA565)
BLIT_MIX(0x4d3450, ALPHA555, ALPHA555)
BLIT_MIX(0x4d3c00, RGBA32, RGBA32)
BLIT_MIX(0x4d4280, BGRA32, BGRA32)
BLIT_MIX(0x4ce800, RGB555, ALPHA555)

#define BLIT_KEYED_MIX(addr, D, S) BLIT(addr, MIX | KEY, D, S, (uint32_t key, uint32_t alpha), .key = key, .alpha = alpha)
BLIT_KEYED_MIX(0x4d4900, BGR24, BGRA32)
BLIT_KEYED_MIX(0x4d4ef0, RGB32, RGBA32)
BLIT_KEYED_MIX(0x4d5500, BGR32, BGRA32)
BLIT_KEYED_MIX(0x4d5b10, RGB565, RGB565)
BLIT_KEYED_MIX(0x4d6080, RGB555, RGB555)
BLIT_KEYED_MIX(0x4d65f0, RGB24, RGB24)
BLIT_KEYED_MIX(0x4d6c50, BGR24, BGR24)
BLIT_KEYED_MIX(0x4d71c0, RGB32, RGB32)
BLIT_KEYED_MIX(0x4d7810, BGR32, BGR32)
BLIT_KEYED_MIX(0x4d7e70, ALPHA565, ALPHA565)
BLIT_KEYED_MIX(0x4d84c0, ALPHA555, ALPHA555)
BLIT_KEYED_MIX(0x4d8b10, RGBA32, RGBA32)
BLIT_KEYED_MIX(0x4d9120, BGRA32, BGRA32)

#define BLIT_MIX2(addr, D, S) BLIT(addr, MIX2, D, S, (uint32_t alpha, uint32_t alpha2), .alpha = alpha, .alpha2 = alpha2)
BLIT_MIX2(0x4d9730, BGR24, BGRA32)
BLIT_MIX2(0x4d9cb0, RGB32, RGBA32)
BLIT_MIX2(0x4da230, BGR32, BGRA32)
BLIT_MIX2(0x4da7c0, RGB565, RGB565)
BLIT_MIX2(0x4dabf0, RGB555, RGB555)
BLIT_MIX2(0x4db020, RGB24, RGB24)
BLIT_MIX2(0x4db630, BGR24, BGR24)
BLIT_MIX2(0x4dbc30, RGB32, RGB32)
BLIT_MIX2(0x4dc200, BGR32, BGR32)
BLIT_MIX2(0x4dc7d0, ALPHA565, ALPHA565)
BLIT_MIX2(0x4dce70, ALPHA555, ALPHA555)
BLIT_MIX2(0x4dd530, RGBA32, RGBA32)
BLIT_MIX2(0x4ddad0, BGRA32, BGRA32)

#define BLIT_KEYED_MIX2(addr, D, S) BLIT(addr, MIX2 | KEY, D, S, (uint32_t key, uint32_t alpha, uint32_t alpha2), .key = key, .alpha = alpha, .alpha2 = alpha2)
BLIT_KEYED_MIX2(0x4de080, BGR24, BGRA32)
BLIT_KEYED_MIX2(0x4de630, RGB32, RGBA32)
BLIT_KEYED_MIX2(0x4debd0, BGR32, BGRA32)
BLIT_KEYED_MIX2(0x4df170, RGB565, RGB565)
BLIT_KEYED_MIX2(0x4df6c0, RGB555, RGB555)
BLIT_KEYED_MIX2(0x4dfc10, RGB24, RGB24)
BLIT_KEYED_MIX2(0x4e0220, BGR24, BGR24)
BLIT_KEYED_MIX2(0x4e0830, RGB32, RGB32)
BLIT_KEYED_MIX2(0x4e0d90, BGR32, BGR32)
BLIT_KEYED_MIX2(0x4e1300, ALPHA565, ALPHA565)
BLIT_KEYED_MIX2(0x4e1970, ALPHA555, ALPHA555)
BLIT_KEYED_MIX2(0x4e1fe0, RGBA32, RGBA32)
BLIT_KEYED_MIX2(0x4e25a0, BGRA32, BGRA32)

#define BLIT_OWN(addr, D, S) BLIT(addr, OWN_ALPHA, D, S, (uint32_t p5), 0)
BLIT_OWN(0x4e2b60, RGB555, ALPHA555)
BLIT_OWN(0x4e2fb0, RGB24, RGBA32)
BLIT_OWN(0x4e3640, BGR24, BGRA32)
BLIT_OWN(0x4e3cd0, RGB32, RGBA32)
BLIT_OWN(0x4e4340, BGR32, BGRA32)
BLIT_OWN(0x4e49c0, ALPHA565, ALPHA565)
BLIT_OWN(0x4e5140, ALPHA555, ALPHA555)
BLIT_OWN(0x4e58c0, RGBA32, RGBA32)
BLIT_OWN(0x4e5ef0, BGRA32, BGRA32)

struct alpha_table { uint8_t of[256]; };
#define BLIT_ALPHA(addr, D, S) BLIT(addr, ALPHA_FROM_TABLE, D, S, (struct alpha_table t), .table = t.of)
BLIT_ALPHA(0x4e6db0, ALPHA555, RGB555)
BLIT_ALPHA(0x4e7120, ALPHA565, ALPHA565)
BLIT_ALPHA(0x4e7490, RGBA32, RGB32)
BLIT_ALPHA(0x4e77a0, RGBA32, RGB24)
BLIT_ALPHA(0x4e7aa0, BGRA32, BGR32)
BLIT_ALPHA(0x4e7db0, BGRA32, BGR24)

#define BLIT_COLOR(addr, D, S) BLIT(addr, COLOR_ONLY, D, S, (uint32_t p5), 0)
BLIT_COLOR(0x4e80c0, ALPHA555, ALPHA555)
BLIT_COLOR(0x4e8370, RGBA32, RGBA32)

#define BLIT_PATTERN(addr, D, S) BLIT(addr, MIX | PATTERN, D, S, (const uint8_t *pattern), .table = pattern)
BLIT_PATTERN(0x4e86b0, RGB24, RGBA32)
BLIT_PATTERN(0x4e8e40, BGR24, BGRA32)
BLIT_PATTERN(0x4e95c0, RGB32, RGBA32)
BLIT_PATTERN(0x4e9d80, BGR32, BGRA32)
BLIT_PATTERN(0x4ea550, RGB565, RGB565)
BLIT_PATTERN(0x4eaca0, RGB555, RGB555)
BLIT_PATTERN(0x4eb3f0, RGB24, RGB24)
BLIT_PATTERN(0x4ebc20, BGR24, BGR24)
BLIT_PATTERN(0x4ec240, RGB32, RGB32)
BLIT_PATTERN(0x4eca10, BGR32, BGR32)

#define BLIT_KEYED_ADD(addr, D, S) BLIT(addr, ADD | KEY, D, S, (uint32_t key), .key = key)
BLIT_KEYED_ADD(0x4fc390, BGR24, BGRA32)
BLIT_KEYED_ADD(0x4fc980, RGB32, RGBA32)
BLIT_KEYED_ADD(0x4fcec0, BGR32, BGRA32)
BLIT_KEYED_ADD(0x4fd3f0, RGB565, RGB565)
BLIT_KEYED_ADD(0x4fd8a0, RGB555, RGB555)
BLIT_KEYED_ADD(0x4fdd90, RGB24, RGB24)
BLIT_KEYED_ADD(0x4fe390, RGB32, RGB32)
BLIT_KEYED_ADD(0x4fe850, ALPHA565, ALPHA565)
BLIT_KEYED_ADD(0x4fedd0, ALPHA555, ALPHA555)
BLIT_KEYED_ADD(0x4ff390, RGBA32, RGBA32)
BLIT_KEYED_ADD(0x4ff8c0, BGRA32, BGRA32)

#define BLIT_ADD_MIX(addr, D, S) BLIT(addr, ADD | LEVEL, D, S, (uint32_t alpha), .alpha = alpha)
BLIT_ADD_MIX(0x4ffdf0, BGR24, BGRA32)
BLIT_ADD_MIX(0x5004c0, RGB32, RGBA32)
BLIT_ADD_MIX(0x500bd0, BGR32, BGRA32)
BLIT_ADD_MIX(0x501ce0, RGB24, RGB24)
BLIT_ADD_MIX(0x5023a0, BGR24, BGR24)
BLIT_ADD_MIX(0x502a60, RGB32, RGB32)
BLIT_ADD_MIX(0x503090, BGR32, BGR32)
BLIT_ADD_MIX(0x5036a0, ALPHA565, ALPHA565)
BLIT_ADD_MIX(0x503d30, ALPHA555, ALPHA555)
BLIT_ADD_MIX(0x5043b0, RGBA32, RGBA32)
BLIT_ADD_MIX(0x5049e0, BGRA32, BGRA32)

#define BLIT_ADD_MIX16(addr, D, S) BLIT(addr, ADD | LEVEL, D, S, (uint32_t p5, uint32_t p6, uint32_t alpha, uint32_t alpha2), .alpha = alpha, .alpha2 = alpha2)
BLIT_ADD_MIX16(0x501230, RGB565, RGB565)
BLIT_ADD_MIX16(0x501780, RGB555, RGB555)

#define BLIT_SUB(addr, D, S) BLIT(addr, SUB, D, S, (uint32_t p5), 0)
BLIT_SUB(0x504fc0, RGB24, RGBA32)
BLIT_SUB(0x505690, BGR24, BGRA32)
BLIT_SUB(0x505d00, RGB32, RGBA32)
BLIT_SUB(0x5062c0, BGR32, BGRA32)
BLIT_SUB(0x5071d0, RGB24, RGB24)
BLIT_SUB(0x507760, RGB32, RGB32)
BLIT_SUB(0x507c00, BGR32, BGR32)
BLIT_SUB(0x5080a0, ALPHA565, ALPHA565)
BLIT_SUB(0x508750, ALPHA555, ALPHA555)
BLIT_SUB(0x508e20, RGBA32, RGBA32)
BLIT_SUB(0x509390, BGRA32, BGRA32)

#define BLIT_SUB16(addr, D, S) BLIT(addr, SUB, D, S, (uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8), 0)
BLIT_SUB16(0x5068f0, RGB565, RGB565)
BLIT_SUB16(0x506d90, RGB555, RGB555)

#define BLIT_KEYED_SUB(addr, D, S) BLIT(addr, SUB | KEY, D, S, (uint32_t key), .key = key)
BLIT_KEYED_SUB(0x509900, BGR24, BGRA32)
BLIT_KEYED_SUB(0x509ef0, RGB32, RGBA32)
BLIT_KEYED_SUB(0x50a430, BGR32, BGRA32)
BLIT_KEYED_SUB(0x50a990, RGB565, RGB565)
BLIT_KEYED_SUB(0x50aed0, RGB555, RGB555)
BLIT_KEYED_SUB(0x50b430, RGB24, RGB24)
BLIT_KEYED_SUB(0x50ba40, RGB32, RGB32)
BLIT_KEYED_SUB(0x50bf20, ALPHA565, ALPHA565)
BLIT_KEYED_SUB(0x50c490, ALPHA555, ALPHA555)
BLIT_KEYED_SUB(0x50ca10, RGBA32, RGBA32)
BLIT_KEYED_SUB(0x50cf10, BGRA32, BGRA32)

#define BLIT_SUB_MIX(addr, D, S) BLIT(addr, SUB | LEVEL, D, S, (uint32_t alpha), .alpha = alpha)
BLIT_SUB_MIX(0x50d410, BGR24, BGRA32)
BLIT_SUB_MIX(0x50daa0, RGB32, RGBA32)
BLIT_SUB_MIX(0x50e170, BGR32, BGRA32)
BLIT_SUB_MIX(0x50f2a0, RGB24, RGB24)
BLIT_SUB_MIX(0x50f920, BGR24, BGR24)
BLIT_SUB_MIX(0x50ffa0, RGB32, RGB32)
BLIT_SUB_MIX(0x5105d0, BGR32, BGR32)
BLIT_SUB_MIX(0x510c40, ALPHA565, ALPHA565)
BLIT_SUB_MIX(0x511260, ALPHA555, ALPHA555)
BLIT_SUB_MIX(0x511870, RGBA32, RGBA32)
BLIT_SUB_MIX(0x511e90, BGRA32, BGRA32)

#define BLIT_SUB_MIX16(addr, D, S) BLIT(addr, SUB | LEVEL, D, S, (uint32_t p5, uint32_t p6, uint32_t alpha, uint32_t alpha2), .alpha = alpha, .alpha2 = alpha2)
BLIT_SUB_MIX16(0x50e7e0, RGB565, RGB565)
BLIT_SUB_MIX16(0x50ed30, RGB555, RGB555)

#define BLIT_KEYED_ADD_MIX(addr, D, S) BLIT(addr, ADD | KEY | LEVEL, D, S, (uint32_t alpha, uint32_t key), .key = key, .alpha = alpha)
BLIT_KEYED_ADD_MIX(0x512470, BGR24, BGRA32)
BLIT_KEYED_ADD_MIX(0x512ae0, RGB32, RGBA32)
BLIT_KEYED_ADD_MIX(0x513130, BGR32, BGRA32)
BLIT_KEYED_ADD_MIX(0x513760, RGB565, RGB565)
BLIT_KEYED_ADD_MIX(0x513c50, RGB555, RGB555)
BLIT_KEYED_ADD_MIX(0x514120, RGB24, RGB24)
BLIT_KEYED_ADD_MIX(0x514820, BGR24, BGR24)
BLIT_KEYED_ADD_MIX(0x514f20, RGB32, RGB32)
BLIT_KEYED_ADD_MIX(0x515530, BGR32, BGR32)
BLIT_KEYED_ADD_MIX(0x515b30, ALPHA565, ALPHA565)
BLIT_KEYED_ADD_MIX(0x516150, ALPHA555, ALPHA555)
BLIT_KEYED_ADD_MIX(0x5167a0, RGBA32, RGBA32)
BLIT_KEYED_ADD_MIX(0x516de0, BGRA32, BGRA32)

#define BLIT_KEYED_SUB_MIX(addr, D, S) BLIT(addr, SUB | KEY | LEVEL, D, S, (uint32_t alpha, uint32_t key), .key = key, .alpha = alpha)
BLIT_KEYED_SUB_MIX(0x517400, BGR24, BGRA32)
BLIT_KEYED_SUB_MIX(0x517a70, RGB32, RGBA32)
BLIT_KEYED_SUB_MIX(0x5180c0, BGR32, BGRA32)
BLIT_KEYED_SUB_MIX(0x5186f0, RGB565, RGB565)
BLIT_KEYED_SUB_MIX(0x518bf0, RGB555, RGB555)
BLIT_KEYED_SUB_MIX(0x5190d0, RGB24, RGB24)
BLIT_KEYED_SUB_MIX(0x5197d0, BGR24, BGR24)
BLIT_KEYED_SUB_MIX(0x519ed0, RGB32, RGB32)
BLIT_KEYED_SUB_MIX(0x51a4e0, BGR32, BGR32)
BLIT_KEYED_SUB_MIX(0x51aae0, ALPHA565, ALPHA565)
BLIT_KEYED_SUB_MIX(0x51b0f0, ALPHA555, ALPHA555)
BLIT_KEYED_SUB_MIX(0x51b730, RGBA32, RGBA32)
BLIT_KEYED_SUB_MIX(0x51bd70, BGRA32, BGRA32)

#define BLIT_ADD(addr, D, S) BLIT(addr, ADD, D, S, (uint32_t p5), 0)
BLIT_ADD(0x4f7940, RGB24, RGBA32)
BLIT_ADD(0x4f7ff0, BGR24, BGRA32)
BLIT_ADD(0x4f8700, RGB32, RGBA32)
BLIT_ADD(0x4f8d40, BGR32, BGRA32)
BLIT_ADD(0x4f9b80, RGB24, RGB24)
BLIT_ADD(0x4fa0f0, RGB32, RGB32)
BLIT_ADD(0x4fa570, BGR32, BGR32)
BLIT_ADD(0x4fa9f0, ALPHA565, ALPHA565)
BLIT_ADD(0x4fb0f0, ALPHA555, ALPHA555)
BLIT_ADD(0x4fb810, RGBA32, RGBA32)
BLIT_ADD(0x4fbdd0, BGRA32, BGRA32)
#define BLIT_ADD16(addr, D, S) BLIT(addr, ADD, D, S, (uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8), 0)
BLIT_ADD16(0x4f9300, RGB565, RGB565)
BLIT_ADD16(0x4f9760, RGB555, RGB555)

/* these exist only inside the functions below */
ROUTINE(keyed_565, COPY | KEY, RGB565, ALPHA565)
ROUTINE(keyed_555, COPY | KEY, RGB555, ALPHA555)
ROUTINE(keyed_24, COPY | KEY, RGB24, RGBA32)
ROUTINE(keyed_mix_565, MIX | KEY, RGB565, ALPHA565)
ROUTINE(keyed_mix_555, MIX | KEY, RGB555, ALPHA555)
ROUTINE(keyed_mix_24, MIX | KEY, RGB24, RGBA32)
ROUTINE(mix2_565, MIX2, RGB565, ALPHA565)
ROUTINE(mix2_555, MIX2, RGB555, ALPHA555)
ROUTINE(mix2_24, MIX2, RGB24, RGBA32)
ROUTINE(keyed_mix2_565, MIX2 | KEY, RGB565, ALPHA565)
ROUTINE(keyed_mix2_555, MIX2 | KEY, RGB555, ALPHA555)
ROUTINE(keyed_mix2_24, MIX2 | KEY, RGB24, RGBA32)
ROUTINE(keyed_add_565, ADD | KEY, RGB565, ALPHA565)
ROUTINE(keyed_add_555, ADD | KEY, RGB555, ALPHA555)
ROUTINE(keyed_add_24, ADD | KEY, RGB24, RGBA32)
ROUTINE(add_mix_565, ADD | LEVEL, RGB565, ALPHA565)
ROUTINE(add_mix_555, ADD | LEVEL, RGB555, ALPHA555)
ROUTINE(add_mix_24, ADD | LEVEL, RGB24, RGBA32)
ROUTINE(keyed_add_mix_565, ADD | KEY | LEVEL, RGB565, ALPHA565)
ROUTINE(keyed_add_mix_555, ADD | KEY | LEVEL, RGB555, ALPHA555)
ROUTINE(keyed_add_mix_24, ADD | KEY | LEVEL, RGB24, RGBA32)
ROUTINE(keyed_sub_565, SUB | KEY, RGB565, ALPHA565)
ROUTINE(keyed_sub_555, SUB | KEY, RGB555, ALPHA555)
ROUTINE(keyed_sub_24, SUB | KEY, RGB24, RGBA32)
ROUTINE(sub_mix_565, SUB | LEVEL, RGB565, ALPHA565)
ROUTINE(sub_mix_555, SUB | LEVEL, RGB555, ALPHA555)
ROUTINE(sub_mix_24, SUB | LEVEL, RGB24, RGBA32)
ROUTINE(keyed_sub_mix_565, SUB | KEY | LEVEL, RGB565, ALPHA565)
ROUTINE(keyed_sub_mix_555, SUB | KEY | LEVEL, RGB555, ALPHA555)
ROUTINE(keyed_sub_mix_24, SUB | KEY | LEVEL, RGB24, RGBA32)
ROUTINE(keyed_555_to_alpha, COPY | KEY, ALPHA555, RGB555)
ROUTINE(keyed_bgr24, COPY | KEY, BGR24, BGRA32)
ROUTINE(keyed_32, COPY | KEY, RGB32, RGBA32)
ROUTINE(plain_add_565, ADD, RGB565, ALPHA565)
ROUTINE(plain_add_555, ADD, RGB555, ALPHA555)
ROUTINE(plain_sub_565, SUB, RGB565, ALPHA565)
ROUTINE(plain_sub_555, SUB, RGB555, ALPHA555)
ROUTINE(pattern_565, MIX | PATTERN, RGB565, ALPHA565)
ROUTINE(pattern_555, MIX | PATTERN, RGB555, ALPHA555)
ROUTINE(mix_565, MIX, RGB565, ALPHA565)
ROUTINE(own_565, OWN_ALPHA, RGB565, ALPHA565)
ROUTINE(alpha_565, ALPHA_FROM_TABLE, ALPHA565, RGB565)
ROUTINE(color_565, COLOR_ONLY, ALPHA565, ALPHA565)
ROUTINE(copy_565, COPY, RGB32, RGB565)

extern const struct routine __start_blit_routines[], __stop_blit_routines[];
static const struct routine *find(int op, int dst, int src) {
    for (const struct routine *r = __start_blit_routines; r < __stop_blit_routines; r++)
        if (r->op == op && r->dst == dst && r->src == src) return r;
    return NULL;
}
static uint32_t draw(int op, struct object *dst, struct object *src, struct how how, int x, int y, const struct Rect *from, const int *size, const struct Rect *clip) {
    static const uint8_t alike[] = { [RGB555] = RGB565, [BGR24] = RGB24, [BGR32] = RGB32, [ALPHA555] = ALPHA565, [BGRA32] = RGBA32 };
    if (!lock(dst, src)) return 1;
    int same = dst->format == src->format;
    const struct routine *r = find(op, dst->format, src->format);
    if (!r && same && dst->format <= BGRA32) r = find(op, alike[dst->format], alike[dst->format]);
    if (r) {
        if (op & KEY) how.key = color_key(src);
        r->draw(&src->s, &dst->s, how, x, y, from, size, clip);
    }
    return unlock(dst, src, r || (same && op != OWN_ALPHA) ? 0 : op == (MIX | PATTERN) ? 1 : 2);
}

/* one surface onto another: 0 when drawn, 1 if one can't be locked, 2 if there's no routine for the two formats (1 for patterns, and mostly 0 if they're the same) */
#define DRAW(addr, name, op, params, ...) \
    GAME_FN(addr, THISCALL, uint32_t, Surface_##name, (struct object *dst, struct object *src, int x, int y, BLIT_ARGS params struct Rect *from, int *size, struct Rect *clip)) { \
        return draw(op, dst, src, (struct how){ __VA_ARGS__ }, x, y, from, size, clip); \
    }
/* the same with an opacity, where the one without does when it's opaque */
#define DRAW_LEVEL(addr, name, op, plain) \
    GAME_FN(addr, THISCALL, uint32_t, Surface_##name, (struct object *dst, struct object *src, int x, int y, uint8_t alpha, struct Rect *from, int *size, struct Rect *clip)) { \
        if (alpha == 0xff) return CALL_THIS(GAME_VAR(uint32_t, dst->vtable + plain), dst, src, x, y, from, size, clip); \
        return draw(op, dst, src, (struct how){ .alpha = alpha, .alpha2 = alpha }, x, y, from, size, clip); \
    }
DRAW(0x4b1760, CopyKeyed, COPY | KEY, (), 0)
DRAW(0x4c8500, MixKeyed, MIX | KEY, (uint8_t alpha,), .alpha = alpha)
DRAW(0x4c7830, Mix, MIX, (uint8_t alpha,), .alpha = alpha)
DRAW(0x4ca570, Mix2Keyed, MIX2 | KEY, (uint8_t alpha, uint8_t alpha2,), .alpha = alpha, .alpha2 = alpha2)
DRAW(0x4c9540, Mix2, MIX2, (uint8_t alpha, uint8_t alpha2,), .alpha = alpha, .alpha2 = alpha2)
DRAW(0x4cb740, MixOwnAlpha, OWN_ALPHA, (), 0)
DRAW(0x4ef870, AddKeyed, ADD | KEY, (), 0)
DRAW(0x4eec70, Add, ADD, (), 0)
DRAW(0x4f23c0, SubKeyed, SUB | KEY, (), 0)
DRAW(0x4f17b0, Sub, SUB, (), 0)
DRAW_LEVEL(0x4f0860, AddMix, ADD | LEVEL, 0xa0)
DRAW_LEVEL(0x4f4300, AddMixKeyed, ADD | KEY | LEVEL, 0x9c)
DRAW_LEVEL(0x4f33b0, SubMix, SUB | LEVEL, 0xa8)
DRAW_LEVEL(0x4f53f0, SubMixKeyed, SUB | KEY | LEVEL, 0xa4)
DRAW(0x4cdb80, MixPattern, MIX | PATTERN, (const uint8_t *pattern,), .table = pattern)

/* only if the source has opacity and the destination doesn't */
GAME_FN(0x4cbe20, THISCALL, uint32_t, Surface_MixAlpha, (struct object *dst, struct object *src, int x, int y, uint8_t alpha, struct Rect *from, int *size, struct Rect *clip)) {
    if (!lock(dst, src)) return 1;
    const struct routine *r = dst->format == src->format ? NULL : find(MIX, dst->format, src->format);
    if (r) r->draw(&src->s, &dst->s, (struct how){ .alpha = alpha }, x, y, from, size, clip);
    return unlock(dst, src, r ? 0 : 2);
}

GAME_FN(0x4cd770, THISCALL, uint32_t, Surface_CopyColor, (struct object *dst, struct object *src, int x, int y, struct Rect *from, int *size, struct Rect *clip)) {
    if (!lock(dst, src)) return 1;
    if (dst->format != src->format) return unlock(dst, src, 2);
    const struct routine *r = find(COLOR_ONLY, dst->format == BGRA32 ? RGBA32 : dst->format, src->format == BGRA32 ? RGBA32 : src->format);
    if (r) r->draw(&src->s, &dst->s, (struct how){ 0 }, x, y, from, size, clip);
    return unlock(dst, src, r ? 0 : 3);
}

/* makes the source's blue the opacity: first up to blue `low`, last from blue `high`, and in between a ramp */
GAME_FN(0x4ccd40, THISCALL, uint32_t, Surface_AlphaFromBlue, (struct object *dst, struct object *src, int low, int high, int first, int last, int x, int y, struct Rect *from, int *size, struct Rect *clip)) {
    if (!lock(dst, src)) return 1;
    uint8_t table[256];
    const struct routine *r = find(ALPHA_FROM_TABLE, dst->format, src->format);
    if (dst->format == src->format && has_alpha(dst->format))   /* the blue is in the same place in these */
        r = is_16bit(dst->format) ? find(ALPHA_FROM_TABLE, ALPHA565, ALPHA565) : find(ALPHA_FROM_TABLE, dst->format, dst->format == RGBA32 ? RGB32 : BGR32);
    if (r) {
        for (int i = 0; i < 256; i++) {
            int v = i > low && i < high ? (last - first) * (i - low) / (high - low) + first : 0;
            table[i] = i >= high ? last : i <= low ? first : v < 0 ? 0 : v > 255 ? 255 : v;
        }
        r->draw(&src->s, &dst->s, (struct how){ .table = table }, x, y, from, size, clip);
    }
    return unlock(dst, src, 0);
}

/* onto 32-bit pixels in memory */
GAME_FN(0x4b3b70, THISCALL, uint32_t, Surface_CopyTo32Bit, (struct object *src, uint32_t to, int x, int y, struct Rect *from, int *size, struct Rect *clip)) {
    if (CALL(Surface_Lock, src)) return 1;
    struct surface *dst = (struct surface *)(uintptr_t)(GAME_VAR(uint32_t, to + 8) + 0x2c);
    if (!(uint8_t)dst->unk0) { CALL(Surface_Unlock, src); return 1; }
    int format = has_alpha(src->format) ? RGBA32 : RGB32;
    const struct routine *r = src->format == RGB32 || src->format == RGBA32 ? find(COPY, RGB32, RGB32) : find(COPY, format, src->format);
    if (r) r->draw(&src->s, dst, (struct how){ 0 }, x, y, from, size, clip);
    CALL(Surface_Unlock, src);
    return 0;
}
