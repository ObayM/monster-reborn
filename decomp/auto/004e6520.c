#include "../decomp.h"

/* Fills step-spaced rectangular blocks of a 24-bit surface with the color at each block's origin. */
GAME_FN(0x4e6520, CDECLCALL, uint32_t, Surface_MosaicRect24,
        (uint32_t unused, uint8_t *surf, int32_t step, void *rectIn))
{
    int32_t rect[4];
    int32_t *clip = (int32_t *)(uintptr_t)CALL(Canvas_ClipRect, surf, rect, rectIn);
    int32_t pitch = (int32_t)FIELD(uint32_t, surf, 8);
    int32_t left = clip[0];
    int32_t top = clip[1];
    int32_t right = clip[2];
    int32_t bottom = clip[3];
    uint32_t pixels = FIELD(uint32_t, surf, 4);

    if (top >= bottom) {
        return 0;
    }

    int32_t y = top;
    uint32_t rowOffset = (uint32_t)top * (uint32_t)pitch;
    uint32_t pitchStep = (uint32_t)pitch * (uint32_t)step;
    int32_t heightLeft = (int32_t)((uint32_t)bottom - (uint32_t)top);

    do {
        int32_t nextY = (int32_t)((uint32_t)y + (uint32_t)step);
        int32_t blockH = heightLeft;
        if (nextY <= bottom) {
            blockH = step;
        }

        if (left < right) {
            int32_t x = left;
            int32_t widthLeft = (int32_t)((uint32_t)right - (uint32_t)left);
            uint32_t pixel = pixels + rowOffset + (uint32_t)left * 3u;
            uint32_t stepBytes = (uint32_t)step * 3u;

            do {
                int32_t nextX = (int32_t)((uint32_t)x + (uint32_t)step);
                int32_t blockW = widthLeft;
                if (nextX <= right) {
                    blockW = step;
                }

                uint8_t byte1 = *(uint8_t *)(uintptr_t)(pixel + 1);
                uint8_t byte0 = *(uint8_t *)(uintptr_t)pixel;
                uint8_t byte2 = *(uint8_t *)(uintptr_t)(pixel + 2);

                if (blockH > 0) {
                    uint32_t rowAddr = pixel;
                    int32_t rows = blockH;
                    do {
                        if (blockW > 0) {
                            uint32_t dst = rowAddr;
                            int32_t cols = blockW;
                            do {
                                *(uint8_t *)(uintptr_t)(dst + 1) = byte1;
                                *(uint8_t *)(uintptr_t)dst = byte0;
                                *(uint8_t *)(uintptr_t)(dst + 2) = byte2;
                                dst += 3u;
                                cols--;
                            } while (cols != 0);
                        }
                        rowAddr += (uint32_t)pitch;
                        rows--;
                    } while (rows != 0);
                }

                widthLeft = (int32_t)((uint32_t)widthLeft - (uint32_t)step);
                pixel += stepBytes;
                x = nextX;
            } while (x < right);
        }

        heightLeft = (int32_t)((uint32_t)heightLeft - (uint32_t)step);
        rowOffset += pitchStep;
        y = nextY;
    } while (y < bottom);

    return 0;
}
