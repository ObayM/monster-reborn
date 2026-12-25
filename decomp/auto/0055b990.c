#include "../types/std.h"

/* Draws a source surface, either directly for large sizes or tiled in 4x4 cells with noise offsets */
GAME_FN(0x55b990, CDECLCALL, uint32_t, Wipe_ShiftedTiles,
        (void *dest, void *src, uint32_t drawX, uint32_t drawY,
         int32_t size, uint32_t mode, uint32_t extra, uint32_t userData))
{
    if (size <= 0)
        return 0;

    /* sizes from 256 up are drawn whole, the noise offsets would be too small to matter */
    if (size >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(dest, 0x0c, src, drawX, drawY, 0, 0, userData);
        case 1:
            return VCALL(dest, 0x08, src, drawX, drawY, 0, 0, userData);
        case 2:
            return VCALL(dest, 0x20, src, drawX, drawY, extra, 0, 0, userData);
        case 3:
            return VCALL(dest, 0x4c, src, drawX, drawY, 0, 0, userData);
        }
    }

    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t *widthOut = (int32_t *)(frame + 0x04);
    int32_t *curY = (int32_t *)(frame + 0x08);
    int32_t *heightOut = (int32_t *)(frame + 0x0c);
    int32_t *shrinkSlot = (int32_t *)(frame + 0x10);
    int32_t *cellWSlot = (int32_t *)(frame + 0x14);
    int32_t *noiseRowX = (int32_t *)(frame + 0x18);
    int32_t *noiseRowY = (int32_t *)(frame + 0x1c);
    void *rect = frame + 0x20;
    int32_t *yoffSlot = (int32_t *)(frame + 0x34);
    int32_t *curX = (int32_t *)(frame + 0x44);

    VCALL(src, 0x38, widthOut, heightOut);
    CALL(Wipe_EnsureTables);

    int32_t height = *heightOut;
    int32_t shrink = (size >> 1) + 1;

    *curY = 0;
    *shrinkSlot = shrink;

    if (height <= 0)
        return 0;

    for (;;) {
        int32_t width = *widthOut;

        *curX = 0;

        if (width > 0) {
            int32_t row = *curY >> 2;

            *noiseRowX = row * 13;
            *noiseRowY = row * 19;

            int32_t x = 0;
            while (x < width) {
                int32_t cell = x >> 2;
                int32_t divisor = *shrinkSlot;
                uint8_t *noise = (uint8_t *)Wipe_Noise;

                int32_t xoff = ((int32_t)noise[((uint32_t)*noiseRowX + (uint32_t)cell) & 0xff] - 0x80) / divisor;
                int32_t yoff = ((int32_t)noise[((uint32_t)*noiseRowY + (uint32_t)cell) & 0xff] - 0x80) / divisor;

                *yoffSlot = yoff;

                int32_t top = *curY;
                int32_t left = x;
                if (left < 0)
                    left = 0;
                if (top < 0)
                    top = 0;

                int32_t cellW = 4;
                *cellWSlot = cellW;
                if (left + cellW > width) {
                    cellW = width - left;
                    *cellWSlot = cellW;
                }

                int32_t cellH = 4;
                if (top + cellH > *heightOut)
                    cellH = *heightOut - top;

                WIN32(SetRect, rect, left, top, left + cellW, top + cellH);

                if (mode <= 3) {
                    uint32_t px = (uint32_t)left + (uint32_t)xoff + drawX;
                    uint32_t py = (uint32_t)top + (uint32_t)yoff + drawY;

                    switch (mode) {
                    case 0:
                        VCALL(dest, 0x0c, src, px, py, rect, 0, userData);
                        break;
                    case 1:
                        VCALL(dest, 0x08, src, px, py, rect, 0, userData);
                        break;
                    case 2:
                        VCALL(dest, 0x20, src, px, py, extra, rect, 0, userData);
                        break;
                    case 3:
                        VCALL(dest, 0x4c, src, px, py, rect, 0, userData);
                        break;
                    }
                }

                x += 4;
                *curX = x;
            }
        }

        int32_t nextY = *curY + 4;
        *curY = nextY;
        if (nextY >= *heightOut)
            break;
    }

    return 0;
}
