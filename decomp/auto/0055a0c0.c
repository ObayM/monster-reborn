#include "../decomp.h"

/* Tiles a transformed rendering primitive in little rotating blocks, or
 * forwards it as one call while the scale is still full. */
GAME_FN(0x55a0c0, CDECLCALL, uint32_t, Wipe_RotateBlocks,
        (uint32_t primitive, uint32_t bounds, uint32_t x, uint32_t y,
         uint32_t scale, uint32_t mode, uint32_t extra, uint32_t flag))
{
    uint8_t *frame = (uint8_t *)guest_frame();

    if ((int32_t)scale <= 0) {
        return 0;
    }

    if ((int32_t)scale >= 0x100 && mode <= 3) {
        uint32_t vtbl = *(uint32_t *)primitive;
        switch (mode) {
        case 0:
            return CALL_THIS(((uint32_t *)vtbl)[3], primitive, bounds, x, y, 0, 0, flag);
        case 1:
            return CALL_THIS(((uint32_t *)vtbl)[2], primitive, bounds, x, y, 0, 0, flag);
        case 2:
            return CALL_THIS(((uint32_t *)vtbl)[8], primitive, bounds, x, y, extra, 0, 0, flag);
        default:
            return CALL_THIS(((uint32_t *)vtbl)[19], primitive, bounds, x, y, 0, 0, flag);
        }
    }

    uint32_t boundsVtbl = *(uint32_t *)bounds;
    CALL_THIS(((uint32_t *)boundsVtbl)[14], bounds, (uint32_t)(frame + 0x14), (uint32_t)(frame + 0x04));
    CALL(Wipe_EnsureTables);

    uint32_t width = *(uint32_t *)(frame + 0x14);
    uint32_t height = *(uint32_t *)(frame + 0x04);

    *(uint32_t *)(frame + 0x0c) = 0;

    uint32_t sum = width + height;
    uint32_t number = sum - (uint32_t)((int32_t)(sum * scale) >> 8);
    *(uint32_t *)(frame + 0x48) = number;

    uint32_t phase = (0x100 - scale) << 1;
    *(uint32_t *)(frame + 0x20) = phase;

    if ((int32_t)height <= 0) {
        return 0;
    }

    uint32_t row = 0;
    while ((int32_t)row < (int32_t)height) {
        *(uint32_t *)(frame + 0x08) = 0;

        if ((int32_t)width > 0) {
            uint32_t ph = *(uint32_t *)(frame + 0x20);
            *(uint32_t *)(frame + 0x18) = ADDR(Math_Cosines) + ((ph >> 2) & 0x1ff) * 4;
            *(uint32_t *)(frame + 0x1c) = ADDR(Math_Cosines) + ((ph - 0x80) & 0x1ff) * 4;

            uint32_t col = 0;
            while ((int32_t)col < (int32_t)width) {
                uint32_t cosX = *(const uint32_t *)*(uint32_t *)(frame + 0x18);
                uint32_t cosY = *(const uint32_t *)*(uint32_t *)(frame + 0x1c);

                uint32_t fromCentreX = col - (uint32_t)((int32_t)width / 2);
                uint32_t prodX = fromCentreX * cosX;
                uint32_t fromCentreY = row - (uint32_t)((int32_t)height / 2);
                uint32_t prodY = fromCentreY * cosY;

                uint32_t blockX = col;
                if ((int32_t)blockX < 0) {
                    blockX = 0;
                }
                uint32_t blockY = row;
                if ((int32_t)blockY < 0) {
                    blockY = 0;
                }

                uint32_t blockWidth = 4;
                if ((int32_t)(blockX + 4) > (int32_t)width) {
                    blockWidth = width - blockX;
                }
                *(uint32_t *)(frame + 0x10) = blockWidth;

                uint32_t blockHeight = 2;
                if ((int32_t)(blockY + 2) > (int32_t)height) {
                    blockHeight = height - blockY;
                }

                WIN32(SetRect, (uint32_t)(frame + 0x24),
                      blockX, blockY, blockX + blockWidth, blockY + blockHeight);

                if (mode <= 3) {
                    uint32_t vtbl = *(uint32_t *)primitive;
                    *(uint32_t *)(frame + 0x10) = vtbl;

                    uint32_t shrink = *(uint32_t *)(frame + 0x48);
                    uint32_t mulY = WIN32(MulDiv, shrink, prodY, 0x1000000);
                    uint32_t drawY = mulY + blockY + y;
                    uint32_t mulX = WIN32(MulDiv, shrink, prodX, 0x1000000);
                    uint32_t drawX = mulX + blockX + x;
                    uint32_t rect = (uint32_t)(frame + 0x24);

                    switch (mode) {
                    case 0:
                        CALL_THIS(((uint32_t *)vtbl)[3], primitive, bounds, drawX, drawY, rect, 0, flag);
                        break;
                    case 1:
                        CALL_THIS(((uint32_t *)vtbl)[2], primitive, bounds, drawX, drawY, rect, 0, flag);
                        break;
                    case 2:
                        CALL_THIS(((uint32_t *)vtbl)[8], primitive, bounds, drawX, drawY, extra, rect, 0, flag);
                        break;
                    default:
                        CALL_THIS(((uint32_t *)vtbl)[19], primitive, bounds, drawX, drawY, rect, 0, flag);
                        break;
                    }
                }

                col += 4;
                *(uint32_t *)(frame + 0x08) = col;
            }
        }

        row += 2;
        *(uint32_t *)(frame + 0x0c) = row;
    }

    return 0;
}
