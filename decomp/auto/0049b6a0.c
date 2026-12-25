#include "../decomp.h"

typedef struct BlitSurface BlitSurface;
struct BlitSurface {
    uint8_t  unk00[0x08]; /* 0x00 */
    uint8_t *base;        /* 0x08 */
    int32_t  rect[4];     /* 0x0c left/top/right/bottom */
    uint8_t  unk1c[0x0c]; /* 0x1c */
    int32_t  pitch;       /* 0x28 */
    uint8_t  unk2c[0x3c]; /* 0x2c */
    int32_t  clip[4];     /* 0x68 */
};
_Static_assert(offsetof(BlitSurface, base) == 0x08 &&
               offsetof(BlitSurface, rect) == 0x0c &&
               offsetof(BlitSurface, pitch) == 0x28 &&
               offsetof(BlitSurface, clip) == 0x68, "BlitSurface");

/* fills the clipped rectangle of a surface's pixels by blending them with a color */
GAME_FN(0x49b6a0, THISCALL, uint32_t, Canvas_SubColorRect,
        (BlitSurface *self, uint32_t color, const int32_t *clipIn)) {
    int32_t *clip = self->clip;

    if (clipIn == NULL) {
        clip[0] = self->rect[0];
        clip[1] = self->rect[1];
        clip[2] = self->rect[2];
        clip[3] = self->rect[3];
    } else {
        clip[0] = clipIn[0];
        clip[1] = clipIn[1];
        clip[2] = clipIn[2];
        clip[3] = clipIn[3];
        if (clip[0] > clip[2]) return 1;
    }

    if ((int32_t)((uint32_t)self->rect[0] - (uint32_t)clip[0]) > 0) clip[0] = self->rect[0];
    if ((int32_t)((uint32_t)self->rect[1] - (uint32_t)clip[1]) > 0) clip[1] = self->rect[1];
    if ((int32_t)((uint32_t)clip[2] - (uint32_t)self->rect[2]) > 0) clip[2] = self->rect[2];
    if ((int32_t)((uint32_t)clip[3] - (uint32_t)self->rect[3]) > 0) clip[3] = self->rect[3];

    if (clip[0] >= clip[2]) return 1;
    if (clip[1] >= clip[3]) return 1;

    uint32_t width  = (uint32_t)clip[2] - (uint32_t)clip[0];
    uint32_t height = (uint32_t)clip[3] - (uint32_t)clip[1];
    uint32_t pitch  = (uint32_t)self->pitch;
    uint32_t gap    = pitch - width * 4;
    uint32_t addr   = pitch * (uint32_t)clip[1] + (uint32_t)clip[0] * 4 + (uint32_t)(uintptr_t)self->base;
    uint32_t rows   = height;

    do {
        uint32_t count = width;
        do {
            uint32_t pixel = *(uint32_t *)(uintptr_t)addr;
            uint32_t borrow = (((pixel & ~color) << 1) + ((pixel ^ ~color) & 0xfefefe)) & 0x1010100;
            borrow = ((borrow >> 8) + 0x7f7f7f) ^ 0x7f7f7f;
            *(uint32_t *)(uintptr_t)addr = (color | borrow) - (pixel | borrow);
            addr += 4;
        } while (--count != 0);
        addr += gap;
    } while (--rows != 0);

    return 0;
}
