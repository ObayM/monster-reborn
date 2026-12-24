#include "../decomp.h"

/* fills a clipped rectangle in step-sized blocks, replicating each block's first pixel */
GAME_FN(0x4983f0, THISCALL, uint32_t, FillRectBlocks_4983f0, (uint32_t self, uint32_t step, uint32_t inRect))
{
    if (step == 0)
        return 0xfffffffeu;

    uint32_t clipped[4];
    volatile uint32_t *rect = (volatile uint32_t *)CALL_THIS(0x496c10, self, clipped, inRect);
    int32_t x1 = (int32_t)rect[0];
    int32_t y = (int32_t)rect[1];
    int32_t x2 = (int32_t)rect[2];
    int32_t y2 = (int32_t)rect[3];

    uint32_t surface = CALL_THIS(0x496c00, self);
    uint32_t pitch = FIELD(uint32_t, surface, 8);
    uint32_t bits = CALL_THIS(0x497810, self);

    if (y >= y2)
        return 0;

    uint32_t left = (uint32_t)y2 - (uint32_t)y;
    uint32_t row = bits + (((uint32_t)y * pitch + (uint32_t)x1) << 2);
    uint32_t row_step = (pitch * step) << 2;

    do {
        int32_t next = (int32_t)((uint32_t)y + step);
        int32_t height = next <= y2 ? (int32_t)step : (int32_t)left;

        if (x1 < x2) {
            uint32_t p = row;
            int32_t x = x1;
            int32_t width = (int32_t)step;
            uint32_t rest = (uint32_t)x2 - (uint32_t)x1;

            do {
                x = (int32_t)((uint32_t)x + (uint32_t)width);
                if (x > x2)
                    width = (int32_t)rest;

                uint32_t value = *(volatile uint32_t *)(uintptr_t)p;
                uint32_t line = p;

                for (int32_t n = height; n > 0; n--) {
                    for (int32_t i = 0; i < width; i++)
                        *(volatile uint32_t *)(uintptr_t)(line + (uint32_t)i * 4) = value;
                    line += pitch << 2;
                }

                width = (int32_t)step;
                p += step << 2;
                rest -= step;
            } while (x < x2);
        }

        left -= step;
        row += row_step;
        y = next;
    } while (y < y2);

    return 0;
}
