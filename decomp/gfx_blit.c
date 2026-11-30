/* 16-bit blitter: clip/scale setup shared by all blit routines, and the colour-keyed copy. */
#include "decomp.h"

struct Rect { int left, top, right, bottom; };

/* surface object: +4 pixel pointer, +8 pitch in bytes, +0xc bounds */
struct Surface { uint32_t unk0; uint8_t *pixels; int pitch; struct Rect bounds; };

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
GAME_FN(0x547180, CDECLCALL, int, Blit_ClipSetup, (const struct Surface *dst, const struct Surface *src, int x, int y,
        struct BlitSetup *out, const struct Rect *src_rect, const int *size, const struct Rect *clip_rect)) {
    struct Rect s = *(src_rect ? src_rect : &src->bounds);
    int src_w = s.right - s.left, src_h = s.bottom - s.top;
    int w = size ? size[0] : src_w, h = size ? size[1] : src_h;
    struct Rect d = { x, y, x + w, y + h };
    struct Rect c = *(clip_rect ? clip_rect : &dst->bounds);
    const struct Rect *b = &dst->bounds;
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

/* Copies (and scales) 16-bit pixels from src to dst, skipping pixels equal to key. Returns 1 when
 * nothing was drawn. Args 1 and 3 are unused. */
GAME_FN(0x4c5430, CDECLCALL, int, Blit16_ColorKey, (uint32_t unused1, const struct Surface *src, uint32_t unused3,
        const struct Surface *dst, uint32_t key, int x, int y, const struct Rect *src_rect, const int *size,
        const struct Rect *clip_rect)) {
    struct BlitSetup s;
    if (Blit_ClipSetup(dst, src, x, y, &s, src_rect, size, clip_rect)) return 1;
    uint16_t k = key;
    int w = s.dst.right - s.dst.left, h = s.dst.bottom - s.dst.top;
    uint8_t *sp = src->pixels + s.src.top * src->pitch + s.src.left * 2;
    uint8_t *dp = dst->pixels + s.dst.top * dst->pitch + s.dst.left * 2;

    if (s.unscaled) {
        /* the source row width equals w here, kept so the row stride matches the original exactly */
        int src_stride = src->pitch + 2 * (w - (s.src.right - s.src.left));
        for (int row = 0; row < h; row++) {
            const uint16_t *p = (const uint16_t *)sp;
            uint16_t *q = (uint16_t *)dp;
            for (int i = 0; i < w; i++)
                if (p[i] != k) q[i] = p[i];
            sp += src_stride;
            dp += dst->pitch;
        }
        return 0;
    }

    int y_err = s.y_err;
    for (int row = 0; row < h; row++) {
        y_err += s.y_rem;
        if (y_err >= 0) { sp += src->pitch; y_err -= s.y_den; }
        const uint16_t *p = (const uint16_t *)sp;
        uint16_t *q = (uint16_t *)dp;
        int x_err = s.x_err;
        for (int i = 0; i < w; i++) {
            x_err += s.x_rem;
            if (x_err >= 0) { p++; x_err -= s.x_den; }
            if (*p != k) *q = *p;
            q++;
            p += s.x_step;
        }
        sp += src->pitch * s.y_step;
        dp += dst->pitch;
    }
    return 0;
}
