#include "../decomp.h"

/* remaps the 24-bit pixels of a clamped rectangle through a seed-derived palette */
GAME_FN(0x498600, THISCALL, uint32_t, Canvas_ScaleRectColors,
        (uint8_t *self, uint32_t seed, int32_t *rect_in)) {
    int32_t out[4];
    uint32_t palret = CALL(Canvas_ClipRect, self, out, rect_in);
    int32_t *rect = (int32_t *)(uintptr_t)palret;

    int32_t x0 = rect[0];
    int32_t y0 = rect[1];
    int32_t x1 = rect[2];
    int32_t y1 = rect[3];

    uint32_t pp = CALL(Canvas_GetBounds, self);
    uint32_t stride = *(uint32_t *)(uintptr_t)(pp + 8);
    uint32_t base = CALL(Canvas_GetPixels, self);

    uint32_t *palette = &GAME_VAR(uint32_t, ADDR(Canvas_RemapTable));

    if (Canvas_RemapLevel != seed) {
        uint32_t acc = 0;
        uint32_t i;
        for (i = 0; i < 256; ++i) {
            palette[i] = acc >> 8;
            acc += seed;
        }
        Canvas_RemapLevel = seed;
    }

    if (y0 >= y1) {
        return 0;
    }

    uint32_t idx = (uint32_t)y0 * stride + (uint32_t)x0;
    uint32_t row_addr = base + idx * 4;
    uint32_t row_step = stride * 4;
    uint32_t rows = (uint32_t)y1 - (uint32_t)y0;

    do {
        if (x0 < x1) {
            uint32_t *p = (uint32_t *)(uintptr_t)row_addr;
            uint32_t cols = (uint32_t)x1 - (uint32_t)x0;
            do {
                uint32_t v = *p;
                uint32_t mapped =
                    (palette[(v >> 16) & 0xff] << 8) +
                    palette[(v >> 8) & 0xff];
                mapped = (mapped << 8) + palette[v & 0xff];
                *p = mapped;
                ++p;
            } while (--cols != 0);
        }
        row_addr += row_step;
    } while (--rows != 0);

    return 0;
}
