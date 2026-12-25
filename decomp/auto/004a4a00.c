#include "../decomp.h"

/* clamps a rectangle and flips the top byte of every pixel inside it */
GAME_FN(0x4a4a00, THISCALL, uint32_t, Canvas_InvertAlpha, (uint8_t *self, int32_t *in_rect)) {
    int32_t out[4];
    int32_t *r;
    int32_t x0, y0, x1, y1;
    int32_t stride;
    uint32_t base;

    r = (int32_t *)CALL(Canvas_ClipRect, self, out, in_rect);
    x0 = r[0];
    y0 = r[1];
    x1 = r[2];
    y1 = r[3];
    stride = *(int32_t *)(uintptr_t)(CALL(Canvas_GetBounds, self) + 8u);
    base = CALL(Canvas_GetPixels, self);

    if (y0 < y1) {
        uint32_t row_bytes = (uint32_t)stride * 4u;
        uint32_t row_addr = base + ((uint32_t)y0 * (uint32_t)stride + (uint32_t)x0) * 4u;
        uint32_t rows = (uint32_t)y1 - (uint32_t)y0;
        do {
            if (x0 < x1) {
                uint32_t cols = (uint32_t)x1 - (uint32_t)x0;
                uint32_t *p = (uint32_t *)(uintptr_t)row_addr;
                do {
                    uint32_t v = *p;
                    *p = v ^ 0xff000000u;
                    p++;
                } while (--cols != 0);
            }
            row_addr += row_bytes;
            rows--;
        } while (rows != 0);
    }
    return 0;
}
