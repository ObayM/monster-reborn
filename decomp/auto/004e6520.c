#include "../decomp.h"

/* Fills step-spaced rectangular blocks of a 24-bit surface with the color at each block's origin. */
GAME_FN(0x4e6520, CDECLCALL, uint32_t, Surface_FillBlocks_4e6520,
        (uint32_t unused, uint8_t *surf, int32_t step, void *rectIn))
{
    int32_t out[4];
    int32_t *pi = (int32_t *)(uintptr_t)CALL_THIS(0x496c10, surf, out, rectIn);
    int32_t stride = (int32_t)FIELD(uint32_t, surf, 8);
    int32_t x0 = pi[0];
    int32_t y0 = pi[1];
    int32_t x1 = pi[2];
    int32_t y1 = pi[3];
    uint32_t base = FIELD(uint32_t, surf, 4);

    if (y0 >= y1) {
        return 0;
    }

    int32_t curY = y0;
    uint32_t rowOffset = (uint32_t)y0 * (uint32_t)stride;
    uint32_t strideStep = (uint32_t)stride * (uint32_t)step;
    int32_t remH = (int32_t)((uint32_t)y1 - (uint32_t)y0);

    do {
        int32_t nextY = (int32_t)((uint32_t)curY + (uint32_t)step);
        int32_t chunkH = remH;
        if (nextY <= y1) {
            chunkH = step;
        }

        if (x0 < x1) {
            int32_t curX = x0;
            int32_t remW = (int32_t)((uint32_t)x1 - (uint32_t)x0);
            uint32_t pixelAddr = base + rowOffset + (uint32_t)x0 * 3u;
            uint32_t step3 = (uint32_t)step * 3u;

            do {
                int32_t nextX = (int32_t)((uint32_t)curX + (uint32_t)step);
                int32_t chunkW = remW;
                if (nextX <= x1) {
                    chunkW = step;
                }

                uint8_t b1 = *(uint8_t *)(uintptr_t)(pixelAddr + 1);
                uint8_t b0 = *(uint8_t *)(uintptr_t)(pixelAddr);
                uint8_t b2 = *(uint8_t *)(uintptr_t)(pixelAddr + 2);

                if (chunkH > 0) {
                    uint32_t rowAddr = pixelAddr;
                    int32_t rows = chunkH;
                    do {
                        if (chunkW > 0) {
                            uint32_t dst = rowAddr;
                            int32_t cols = chunkW;
                            do {
                                *(uint8_t *)(uintptr_t)(dst + 1) = b1;
                                *(uint8_t *)(uintptr_t)(dst) = b0;
                                *(uint8_t *)(uintptr_t)(dst + 2) = b2;
                                dst += 3u;
                                cols--;
                            } while (cols != 0);
                        }
                        rowAddr += (uint32_t)stride;
                        rows--;
                    } while (rows != 0);
                }

                remW = (int32_t)((uint32_t)remW - (uint32_t)step);
                pixelAddr += step3;
                curX = nextX;
            } while (curX < x1);
        }

        remH = (int32_t)((uint32_t)remH - (uint32_t)step);
        rowOffset += strideStep;
        curY = nextY;
    } while (curY < y1);

    return 0;
}
