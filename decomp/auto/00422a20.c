#include "../types/surface.h"

/* draws a rotated, scaled quad: builds dest/src quads and calls the blit routine at Surface_BlitQuad */
GAME_FN(0x422a20, CDECLCALL, uint32_t, Surface_DrawRotated,
        (void *target, Surface *surface, int32_t x, int32_t y, uint32_t angle, int32_t scale_x, int32_t scale_y, uint32_t alpha)) {
    int32_t size[2] = {0, 0};
    VCALL(surface, SURFACE_GET_SIZE, size, &size[1]);
    if (scale_x == 0 || scale_y == 0) {
        return 0;
    }

    int32_t width = (int32_t)WIN32(MulDiv, size[0] - 1, scale_x, 0x10000);
    int32_t height = (int32_t)WIN32(MulDiv, size[1] - 1, scale_y, 0x10000);
    *(int32_t *)((uint8_t *)guest_frame() + 0x70) = height;
    if (width == 0 || height == 0) {
        return 0;
    }

    int32_t left = surface->clip_left;
    int32_t top = surface->clip_top;
    int32_t right = surface->clip_right;
    int32_t bottom = surface->clip_bottom;
    int32_t src[8] = {
        left, top,
        right - 1, top,
        right - 1, bottom - 1,
        left, bottom - 1,
    };

    int32_t c = Math_Cosines[angle & 0x1ff];
    int32_t s = Math_Cosines[(angle - 0x80) & 0x1ff];
    int32_t nx = -(width / 2);
    int32_t ny = -(height / 2);
    int32_t px = (width + 1) / 2;
    int32_t py = (height + 1) / 2;

#define MUL(p, q) ((uint32_t)(p) * (uint32_t)(q))
    int32_t dst[8];
    dst[0] = ((int32_t)(MUL(nx, c) - MUL(ny, s)) >> 16) + x;
    dst[1] = ((int32_t)(MUL(ny, c) + MUL(nx, s)) >> 16) + y;
    dst[2] = ((int32_t)(MUL(px, c) - MUL(ny, s)) >> 16) + x;
    dst[3] = ((int32_t)(MUL(ny, c) + MUL(px, s)) >> 16) + y;
    dst[4] = ((int32_t)(MUL(px, c) - MUL(py, s)) >> 16) + x;
    dst[5] = ((int32_t)(MUL(py, c) + MUL(px, s)) >> 16) + y;
    dst[6] = ((int32_t)(MUL(nx, c) - MUL(py, s)) >> 16) + x;
    dst[7] = ((int32_t)(MUL(py, c) + MUL(nx, s)) >> 16) + y;
#undef MUL

    return CALL(Surface_BlitQuad, target, surface, src, dst, alpha, 0, 4);
}
