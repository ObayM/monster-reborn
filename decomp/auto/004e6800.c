#include "../decomp.h"

/* Fills the clamped region of a 4-byte-stride surface with step-sized blocks, replicating each block's top-left 3-byte pixel value. */
GAME_FN(0x4e6800, CDECLCALL, int32_t, Surface_MosaicRect24In32,
        (uint32_t unused_param, uint8_t *surface, int32_t step, int32_t *in_rect))
{
    int32_t rect[4];
    int32_t *clamped = (int32_t *)(uint32_t)CALL(Canvas_ClipRect, surface, rect, in_rect);
    int32_t stride = FIELD(int32_t, surface, 8);
    uint8_t *base = FIELD(uint8_t *, surface, 4);
    int32_t x0 = clamped[0];
    int32_t y0 = clamped[1];
    int32_t x1 = clamped[2];
    int32_t y1 = clamped[3];

    if (y0 >= y1) {
        return 0;
    }

    uint32_t rowOffset = (uint32_t)y0 * (uint32_t)stride;
    uint32_t strideStep = (uint32_t)stride * (uint32_t)step;
    int32_t remainingY = (int32_t)((uint32_t)y1 - (uint32_t)y0);
    int32_t y = y0;

    for (;;) {
        y = (int32_t)((uint32_t)y + (uint32_t)step);

        int32_t blockH = remainingY;
        if (y <= y1) {
            blockH = step;
        }

        if (x0 < x1) {
            int32_t x = x0;
            uint32_t offset = rowOffset + (uint32_t)x0 * 4u;
            uint8_t *p = base + offset;
            int32_t remainingX = (int32_t)((uint32_t)x1 - (uint32_t)x0);

            for (;;) {
                x = (int32_t)((uint32_t)x + (uint32_t)step);

                int32_t blockW;
                if (x <= x1) {
                    blockW = step;
                } else {
                    blockW = remainingX;
                }

                uint16_t c16 = *(uint16_t *)p;
                uint8_t c8 = *(uint8_t *)(p + 2);

                if (blockH > 0) {
                    int32_t h = blockH;
                    uint8_t *row = p;
                    do {
                        if (blockW > 0) {
                            uint8_t *q = row;
                            int32_t cnt = blockW;
                            do {
                                *(uint16_t *)q = c16;
                                *(uint8_t *)(q + 2) = c8;
                                q = q + 4u;
                                cnt = cnt - 1;
                            } while (cnt != 0);
                        }
                        row = row + (uint32_t)stride;
                        h = h - 1;
                    } while (h != 0);
                }

                p = p + (uint32_t)step * 4u;
                remainingX = (int32_t)((uint32_t)remainingX - (uint32_t)step);

                if (x < x1) {
                    continue;
                }
                break;
            }
        }

        remainingY = (int32_t)((uint32_t)remainingY - (uint32_t)step);
        rowOffset = rowOffset + strideStep;

        if (y < y1) {
            continue;
        }
        break;
    }

    return 0;
}
