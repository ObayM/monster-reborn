#include "../decomp.h"

typedef struct ImageFilter ImageFilter;
struct ImageFilter {
    uint32_t unknown0;   /* 0x00 */
    uint32_t unknown1;   /* 0x04 */
    uint32_t *pixels;    /* 0x08 */
    int32_t left;        /* 0x0c */
    int32_t top;         /* 0x10 */
    int32_t right;       /* 0x14 */
    int32_t bottom;      /* 0x18 */
};
_Static_assert(
    offsetof(ImageFilter, pixels) == 0x08 &&
    offsetof(ImageFilter, left) == 0x0c &&
    offsetof(ImageFilter, top) == 0x10 &&
    offsetof(ImageFilter, right) == 0x14 &&
    offsetof(ImageFilter, bottom) == 0x18,
    "ImageFilter");

/* Applies the packed-pixel neighborhood filter to the clipped rectangle of an image. */
GAME_FN(0x498110, THISCALL, uint32_t, Image_BlurRect_498110, (ImageFilter *self, int32_t *rect)) {
    int32_t xmin, ymin, xmax, ymax;

    if (rect == NULL) {
        xmin = self->left;
        ymin = self->top;
        xmax = self->right;
        ymax = self->bottom;
    } else {
        xmin = rect[0];
        ymin = rect[1];
        xmax = rect[2];
        ymax = rect[3];
    }

    if (xmin < self->left) {
        xmin = self->left;
    }
    if (ymin < self->top) {
        ymin = self->top;
    }
    if (xmax > self->right) {
        xmax = self->right;
    }
    if (ymax > self->bottom) {
        ymax = self->bottom;
    }

    if (xmin >= xmax || ymin >= ymax) {
        return 1;
    }

    int32_t width = (int32_t)((uint32_t)xmax - (uint32_t)xmin);
    if (width <= 3) {
        return 2;
    }

    int32_t height = (int32_t)((uint32_t)ymax - (uint32_t)ymin);
    if (height <= 3) {
        return 2;
    }

    uint32_t *buf = (uint32_t *)CALL_CDECL(0x54a1d0, (uint32_t)width * 4u);
    uint32_t stride = (uint32_t)self->right;
    uint8_t *base = (uint8_t *)self->pixels;

    int32_t y = ymin;
    int32_t limit = (int32_t)((uint32_t)ymax - 1u);

    while (y < limit) {
        uint32_t cur_idx = (uint32_t)y * stride + (uint32_t)xmin;
        uint32_t prev_idx = ((uint32_t)y - 1u) * stride + (uint32_t)xmin;
        uint32_t next_idx = ((uint32_t)y + 1u) * stride + (uint32_t)xmin;

        uint32_t *cur = (uint32_t *)(base + cur_idx * 4u);
        uint32_t *prev = (uint32_t *)(base + prev_idx * 4u);
        uint32_t *next = (uint32_t *)(base + next_idx * 4u);

        if (y == ymin) {
            for (int32_t k = 0; k < width; k++) {
                buf[k] = cur[k];
            }
        } else {
            uint32_t c = cur[0] & 0x3ff8f8f8u;
            uint32_t r = cur[1] & 0x7ff8f8f8u;
            uint32_t v = r + c * 2u;

            uint32_t n = next[0] & 0xfff8f8f8u;
            v = n + v * 2u;

            uint32_t p = prev[0] & 0xfff8f8f8u;
            v += p;
            v >>= 3;

            uint32_t old = buf[0];
            prev[0] = old;
            buf[0] = v;

            for (int32_t k = 1; k < width - 1; k++) {
                c = cur[k] & 0x3ff8f8f8u;
                r = cur[k + 1] & 0xfff8f8f8u;
                uint32_t l = cur[k - 1] & 0xfff8f8f8u;
                n = next[k] & 0xfff8f8f8u;
                p = prev[k] & 0xfff8f8f8u;

                v = r + c * 4u;
                v += l;
                v += n;
                v += p;
                v >>= 3;

                old = buf[k];
                prev[k] = old;
                buf[k] = v;
            }

            int32_t k = width - 1;
            c = cur[k] & 0x3ff8f8f8u;
            uint32_t l = cur[k - 1] & 0x7ff8f8f8u;
            v = l + c * 2u;

            n = next[k] & 0xfff8f8f8u;
            v = n + v * 2u;

            p = prev[k] & 0xfff8f8f8u;
            v += p;
            v >>= 3;

            old = buf[k];
            prev[k] = old;
            buf[k] = v;
        }

        y = (int32_t)((uint32_t)y + 1u);
    }

    int32_t target_y = (int32_t)((uint32_t)y - 1u);
    uint32_t final_idx = (uint32_t)target_y * stride + (uint32_t)xmin;
    uint8_t *dest1 = base + final_idx * 4u;

    for (int32_t k = 0; k < width; k++) {
        ((uint32_t *)dest1)[k] = buf[k];
    }

    uint8_t *dest2 = dest1 + stride * 4u;
    for (int32_t k = 0; k < width; k++) {
        ((uint32_t *)dest2)[k] = buf[k];
    }

    if (buf != NULL) {
        CALL_CDECL(0x54a2d0, (uint32_t)buf);
    }

    return 0;
}
