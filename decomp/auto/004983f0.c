#include "../decomp.h"

/* fills a clipped rectangle in step-sized blocks, replicating each block's first pixel */
GAME_FN(0x4983f0, THISCALL, uint32_t, Canvas_Mosaic, (uint32_t self, uint32_t step, uint32_t inRect))
{
    if (step == 0)
        return 0xfffffffeu;

    int32_t clipped[4];
    int32_t *rect = (int32_t *)CALL(Canvas_ClipRect, self, clipped, inRect);
    int32_t left = rect[0];
    int32_t top = rect[1];
    int32_t right = rect[2];
    int32_t bottom = rect[3];

    uint32_t bounds = CALL(Canvas_GetBounds, self);
    uint32_t pitch = FIELD(uint32_t, bounds, 8);
    uint32_t pixels = CALL(Canvas_GetPixels, self);

    if (top >= bottom)
        return 0;

    uint32_t rows_left = (uint32_t)bottom - (uint32_t)top;
    uint32_t row = pixels + (((uint32_t)top * pitch + (uint32_t)left) << 2);
    uint32_t row_step = (pitch * step) << 2;

    do {
        int32_t next_top = (int32_t)((uint32_t)top + step);
        int32_t block_height = next_top <= bottom ? (int32_t)step : (int32_t)rows_left;

        if (left < right) {
            uint32_t block = row;
            int32_t x = left;
            int32_t width = (int32_t)step;
            uint32_t rest = (uint32_t)right - (uint32_t)left;

            do {
                x = (int32_t)((uint32_t)x + (uint32_t)width);
                if (x > right)
                    width = (int32_t)rest;

                uint32_t value = *(volatile uint32_t *)(uintptr_t)block;
                uint32_t line = block;

                for (int32_t n = block_height; n > 0; n--) {
                    for (int32_t i = 0; i < width; i++)
                        *(volatile uint32_t *)(uintptr_t)(line + (uint32_t)i * 4) = value;
                    line += pitch << 2;
                }

                width = (int32_t)step;
                block += step << 2;
                rest -= step;
            } while (x < right);
        }

        rows_left -= step;
        row += row_step;
        top = next_top;
    } while (top < bottom);

    return 0;
}
