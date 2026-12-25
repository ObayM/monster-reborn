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
GAME_FN(0x498110, THISCALL, uint32_t, Canvas_BlurRect, (ImageFilter *self, int32_t *rect)) {
    int32_t min_x, min_y, max_x, max_y;

    if (rect == NULL) {
        min_x = self->left;
        min_y = self->top;
        max_x = self->right;
        max_y = self->bottom;
    } else {
        min_x = rect[0];
        min_y = rect[1];
        max_x = rect[2];
        max_y = rect[3];
    }

    if (min_x < self->left) {
        min_x = self->left;
    }
    if (min_y < self->top) {
        min_y = self->top;
    }
    if (max_x > self->right) {
        max_x = self->right;
    }
    if (max_y > self->bottom) {
        max_y = self->bottom;
    }

    if (min_x >= max_x || min_y >= max_y) {
        return 1;
    }

    int32_t width = (int32_t)((uint32_t)max_x - (uint32_t)min_x);
    if (width <= 3) {
        return 2;
    }

    int32_t height = (int32_t)((uint32_t)max_y - (uint32_t)min_y);
    if (height <= 3) {
        return 2;
    }

    uint32_t *saved = (uint32_t *)CALL(Mem_Alloc, (uint32_t)width * 4u);
    uint32_t stride = (uint32_t)self->right;
    uint8_t *base = (uint8_t *)self->pixels;

    int32_t y = min_y;
    int32_t limit = (int32_t)((uint32_t)max_y - 1u);

    while (y < limit) {
        uint32_t cur_idx = (uint32_t)y * stride + (uint32_t)min_x;
        uint32_t prev_idx = ((uint32_t)y - 1u) * stride + (uint32_t)min_x;
        uint32_t next_idx = ((uint32_t)y + 1u) * stride + (uint32_t)min_x;

        uint32_t *cur = (uint32_t *)(base + cur_idx * 4u);
        uint32_t *prev = (uint32_t *)(base + prev_idx * 4u);
        uint32_t *next = (uint32_t *)(base + next_idx * 4u);

        if (y == min_y) {
            for (int32_t x = 0; x < width; x++) {
                saved[x] = cur[x];
            }
        } else {
            uint32_t center, right, below, above, value, old;

            center = cur[0] & 0x3ff8f8f8;
            right = cur[1] & 0x7ff8f8f8;
            value = right + center * 2;

            below = next[0] & 0xfff8f8f8;
            value = below + value * 2;

            above = prev[0] & 0xfff8f8f8;
            value += above;
            value >>= 3;

            old = saved[0];
            prev[0] = old;
            saved[0] = value;

            for (int32_t x = 1; x < width - 1; x++) {
                center = cur[x] & 0x3ff8f8f8;
                right = cur[x + 1] & 0xfff8f8f8;
                uint32_t left = cur[x - 1] & 0xfff8f8f8;
                below = next[x] & 0xfff8f8f8;
                above = prev[x] & 0xfff8f8f8;

                value = right + center * 4;
                value += left;
                value += below;
                value += above;
                value >>= 3;

                old = saved[x];
                prev[x] = old;
                saved[x] = value;
            }

            int32_t x = width - 1;
            center = cur[x] & 0x3ff8f8f8;
            uint32_t left = cur[x - 1] & 0x7ff8f8f8;
            value = left + center * 2;

            below = next[x] & 0xfff8f8f8;
            value = below + value * 2;

            above = prev[x] & 0xfff8f8f8;
            value += above;
            value >>= 3;

            old = saved[x];
            prev[x] = old;
            saved[x] = value;
        }

        y = (int32_t)((uint32_t)y + 1u);
    }

    int32_t last_y = (int32_t)((uint32_t)y - 1u);
    uint32_t final_idx = (uint32_t)last_y * stride + (uint32_t)min_x;
    uint8_t *dest1 = base + final_idx * 4u;

    for (int32_t x = 0; x < width; x++) {
        ((uint32_t *)dest1)[x] = saved[x];
    }

    uint8_t *dest2 = dest1 + stride * 4u;
    for (int32_t x = 0; x < width; x++) {
        ((uint32_t *)dest2)[x] = saved[x];
    }

    if (saved != NULL) {
        CALL(Mem_Free, (uint32_t)saved);
    }

    return 0;
}
