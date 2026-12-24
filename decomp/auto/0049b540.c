#include "../decomp.h"

/* clamps the surface's rect to its bound rect and blends a masked add over the region; returns 1 if empty/invalid */
typedef struct Surface Surface;
struct Surface {
    uint8_t pad0[0x08];             /* 0x00 */
    uint32_t *pixels;               /* 0x08 */
    int32_t boundLeft;              /* 0x0c */
    int32_t boundTop;               /* 0x10 */
    int32_t boundRight;             /* 0x14 */
    int32_t boundBottom;            /* 0x18 */
    uint8_t pad1[0x28 - 0x1c];      /* 0x1c */
    int32_t stride;                 /* 0x28 */
    uint8_t pad2[0x68 - 0x2c];      /* 0x2c */
    int32_t left;                   /* 0x68 */
    int32_t top;                    /* 0x6c */
    int32_t right;                  /* 0x70 */
    int32_t bottom;                 /* 0x74 */
};
_Static_assert(offsetof(Surface, pixels) == 0x08 &&
               offsetof(Surface, boundLeft) == 0x0c &&
               offsetof(Surface, boundTop) == 0x10 &&
               offsetof(Surface, boundRight) == 0x14 &&
               offsetof(Surface, boundBottom) == 0x18 &&
               offsetof(Surface, stride) == 0x28 &&
               offsetof(Surface, left) == 0x68 &&
               offsetof(Surface, top) == 0x6c &&
               offsetof(Surface, right) == 0x70 &&
               offsetof(Surface, bottom) == 0x74, "Surface");

GAME_FN(0x49b540, THISCALL, int32_t, Surface_BlendRect_49b540, (Surface *self, uint32_t mask, const int32_t *rect)) {
    if (rect == NULL) {
        self->left = self->boundLeft;
        self->top = self->boundTop;
        self->right = self->boundRight;
        self->bottom = self->boundBottom;
    } else {
        self->left = rect[0];
        self->top = rect[1];
        self->right = rect[2];
        self->bottom = rect[3];
        if (self->left > self->right) return 1;
    }

    if ((int32_t)((uint32_t)self->boundLeft - (uint32_t)self->left) > 0) self->left = self->boundLeft;
    if ((int32_t)((uint32_t)self->boundTop - (uint32_t)self->top) > 0) self->top = self->boundTop;
    if ((int32_t)((uint32_t)self->right - (uint32_t)self->boundRight) > 0) self->right = self->boundRight;
    if ((int32_t)((uint32_t)self->bottom - (uint32_t)self->boundBottom) > 0) self->bottom = self->boundBottom;

    if (self->left >= self->right) return 1;
    if (self->top >= self->bottom) return 1;

    /* never zero here; counted down like the original, even if the difference overflows */
    uint32_t width = (uint32_t)self->right - (uint32_t)self->left;
    uint32_t height = (uint32_t)self->bottom - (uint32_t)self->top;
    uint32_t stride = (uint32_t)self->stride;
    uint8_t *row = (uint8_t *)self->pixels
                 + ((uint32_t)self->stride * (uint32_t)self->top)
                 + (uint32_t)self->left * 4u;

    do {
        uint32_t *q = (uint32_t *)row;
        uint32_t n = width;
        do {
            uint32_t v = *q;
            uint32_t a = ((v & mask) << 1) + ((v ^ mask) & 0xfefefeu);
            a &= 0x1010100u;
            a >>= 8;
            a += 0x7f7f7fu;
            uint32_t b = a ^ 0x7f7f7fu;
            *q = ((v + mask) - b) | b;
            q++;
        } while (--n);
        row += stride;
    } while (--height);
    return 0;
}
