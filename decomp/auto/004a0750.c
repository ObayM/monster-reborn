#include "../decomp.h"

/* applies a mapped alpha/palette conversion to a clamped rectangle of a surface */
GAME_FN(0x4a0750, THISCALL, uint32_t, Canvas_ScaleAlpha, (void *self, uint32_t arg1, uint32_t arg2)) {
    if (arg1 == 0x100) {
        return 0;
    }

    int32_t *out = (int32_t *)((uint8_t *)guest_frame() + 0x18);
    int32_t *rect = (int32_t *)(uintptr_t)CALL(Canvas_ClipRect, self, out, (int32_t *)(uintptr_t)arg2);

    int32_t left = rect[0];
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];

    uint32_t obj = CALL(Canvas_GetBounds, self);
    uint32_t stride = *(uint32_t *)(uintptr_t)(obj + 8);
    uint32_t base = CALL(Canvas_GetPixels, self);

    uint32_t *table = &GAME_VAR(uint32_t, ADDR(Canvas_ScaleAlphaTable));

    if (Canvas_ScaleAlphaLevel != arg1) {
        Canvas_ScaleAlphaLevel = arg1;
        uint32_t step = arg1 << 16;
        uint32_t acc = 0;
        for (uint32_t i = 0; i < 256; ++i) {
            table[i] = acc & 0xff000000u;
            acc += step;
        }
    }

    if (top < bottom) {
        uint32_t stride4 = stride * 4u;
        uint32_t offset = ((uint32_t)top * stride + (uint32_t)left) * 4u;
        uint32_t row = base + offset;
        uint32_t height = (uint32_t)bottom - (uint32_t)top;

        for (uint32_t h = height; h != 0; --h) {
            if (left < right) {
                uint32_t width = (uint32_t)right - (uint32_t)left;
                uint32_t *p = (uint32_t *)(uintptr_t)row;

                for (uint32_t w = width; w != 0; --w) {
                    uint32_t pixel = *p;
                    uint32_t mapped = table[pixel >> 24] + (pixel & 0x00ffffffu);
                    *p++ = mapped;
                }
            }
            row += stride4;
        }
    }

    return 0;
}
