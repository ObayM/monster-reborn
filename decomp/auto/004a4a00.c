#include "../types/canvas.h"

/* clamps a rectangle and flips the top byte of every pixel inside it */
GAME_FN(0x4a4a00, THISCALL, uint32_t, Canvas_InvertAlpha, (Canvas *self, int32_t *in_rect)) {
    int32_t clip[4];
    int32_t *rect = (int32_t *)CALL(Canvas_ClipRect, self, clip, in_rect);
    int32_t left = rect[0];
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];
    int32_t *bounds = (int32_t *)CALL(Canvas_GetBounds, self);
    uint32_t stride = (uint32_t)bounds[2];
    uint32_t base = CALL(Canvas_GetPixels, self);

    if (top < bottom) {
        uint32_t row_bytes = stride * 4u;
        uint32_t row_addr = base + ((uint32_t)top * stride + (uint32_t)left) * 4u;
        uint32_t rows = (uint32_t)bottom - (uint32_t)top;
        do {
            if (left < right) {
                uint32_t cols = (uint32_t)right - (uint32_t)left;
                uint32_t *pixel = (uint32_t *)(uintptr_t)row_addr;
                do {
                    *pixel ^= 0xff000000u;
                    pixel++;
                } while (--cols != 0);
            }
            row_addr += row_bytes;
            rows--;
        } while (rows != 0);
    }
    return 0;
}
