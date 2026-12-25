#include "../decomp.h"

/* remaps the 24-bit pixels of a clamped rectangle through a seed-derived palette */
GAME_FN(0x498600, THISCALL, uint32_t, Canvas_ScaleRectColors,
        (uint8_t *self, uint32_t seed, int32_t *rect_in)) {
    int32_t out[4];
    int32_t *rect = (int32_t *)CALL(Canvas_ClipRect, self, out, rect_in);

    int32_t x0 = rect[0];
    int32_t y0 = rect[1];
    int32_t x1 = rect[2];
    int32_t y1 = rect[3];

    uint32_t bounds = CALL(Canvas_GetBounds, self);
    uint32_t pitch = *(uint32_t *)(uintptr_t)(bounds + 8);
    uint32_t pixels = CALL(Canvas_GetPixels, self);

    uint32_t *palette = Canvas_RemapTable;

    if (Canvas_RemapLevel != seed) {
        uint32_t acc = 0;
        for (uint32_t i = 0; i < 256; i++) {
            palette[i] = acc >> 8;
            acc += seed;
        }
        Canvas_RemapLevel = seed;
    }

    if (y0 >= y1)
        return 0;

    uint32_t row = pixels + ((uint32_t)y0 * pitch + (uint32_t)x0) * 4;
    uint32_t row_step = pitch * 4;
    uint32_t rows = (uint32_t)y1 - (uint32_t)y0;

    do {
        if (x0 < x1) {
            uint32_t *p = (uint32_t *)(uintptr_t)row;
            uint32_t cols = (uint32_t)x1 - (uint32_t)x0;
            do {
                uint32_t value = *p;
                uint32_t mapped = (palette[(value >> 16) & 0xff] << 8) + palette[(value >> 8) & 0xff];
                *p = (mapped << 8) + palette[value & 0xff];
                p++;
            } while (--cols != 0);
        }
        row += row_step;
    } while (--rows != 0);

    return 0;
}
