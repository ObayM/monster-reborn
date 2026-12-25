#include "../types/canvas.h"

/* applies a mapped alpha/palette conversion to a clamped rectangle of a surface */
GAME_FN(0x4a0750, THISCALL, uint32_t, Canvas_ScaleAlpha, (Canvas *self, uint32_t level, int32_t *in_rect)) {
    if (level == 0x100) {
        return 0;
    }

    int32_t *out = (int32_t *)((uint8_t *)guest_frame() + 0x18);
    int32_t *rect = (int32_t *)(uintptr_t)CALL(Canvas_ClipRect, self, out, in_rect);

    int32_t left = rect[0];
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];

    uint32_t bounds = CALL(Canvas_GetBounds, self);
    uint32_t stride = *(uint32_t *)(uintptr_t)(bounds + 8);
    uint32_t base = CALL(Canvas_GetPixels, self);

    uint32_t *table = &GAME_VAR(uint32_t, ADDR(Canvas_ScaleAlphaTable));

    if (Canvas_ScaleAlphaLevel != level) {
        Canvas_ScaleAlphaLevel = level;
        uint32_t step = level << 16;
        uint32_t acc = 0;
        for (uint32_t i = 0; i < 256; ++i) {
            table[i] = acc & 0xff000000;
            acc += step;
        }
    }

    if (top < bottom) {
        uint32_t row_stride = stride * 4;
        uint32_t offset = ((uint32_t)top * stride + (uint32_t)left) * 4;
        uint32_t row = base + offset;
        uint32_t height = (uint32_t)bottom - (uint32_t)top;

        for (uint32_t y = height; y != 0; --y) {
            if (left < right) {
                uint32_t width = (uint32_t)right - (uint32_t)left;
                uint32_t *pixel = (uint32_t *)(uintptr_t)row;

                for (uint32_t x = width; x != 0; --x) {
                    uint32_t value = *pixel;
                    uint32_t mapped = table[value >> 24] + (value & 0x00ffffff);
                    *pixel++ = mapped;
                }
            }
            row += row_stride;
        }
    }

    return 0;
}
