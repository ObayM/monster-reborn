#include "../decomp.h"

/* shifts a 16.16 fixed point product down to an integer (one is 0x10000 in the cosine table) */
static int32_t Fixed_Down(int32_t factor, int32_t value) {
    uint32_t product = (uint32_t)factor * (uint32_t)value;
    uint32_t whole = product >> 16;
    if (product & 0x80000000u) whole |= 0xffff0000u;
    return (int32_t)whole;
}

/* draws a clipped, rotated and tiled rectangle using the target object's vtable */
GAME_FN(0x55a7d0, CDECLCALL, uint32_t, Wipe_RotateSquares, (uint32_t target, uint32_t source, uint32_t destX, uint32_t destY, int32_t count, uint32_t mode, uint32_t arg7, uint32_t arg8)) {
    int32_t sourceWidth = 0;
    int32_t sourceHeight = 0;

    if (count <= 0) {
        return 0;
    }

    /* with a full turn drawn the unrotated draw modes are enough */
    if (count >= 0x100 && mode <= 3u) {
        switch (mode) {
        case 0:
            return CALL_THIS(((uint32_t *)*(uint32_t *)target)[3], target, source, destX, destY, 0, 0, arg8);
        case 1:
            return CALL_THIS(((uint32_t *)*(uint32_t *)target)[2], target, source, destX, destY, 0, 0, arg8);
        case 2:
            return CALL_THIS(((uint32_t *)*(uint32_t *)target)[8], target, source, destX, destY, arg7, 0, 0, arg8);
        case 3:
            return CALL_THIS(((uint32_t *)*(uint32_t *)target)[19], target, source, destX, destY, 0, 0, arg8);
        }
    }

    CALL_THIS(((uint32_t *)*(uint32_t *)source)[14], source, &sourceWidth, &sourceHeight);
    CALL(Wipe_EnsureTables);

    /* the turn left to draw, as an index into the 0x200 entry cosine table */
    uint32_t angle = (0x100u - (uint32_t)count) << 1;

    if (sourceHeight <= 0) {
        return 0;
    }

    for (int32_t tileY = 0; tileY < sourceHeight; tileY += 4) {
        if (sourceWidth > 0) {
            uint32_t angleA = (angle - 0x80) & 0x1ff;
            uint32_t angleB = angle & 0x1ff;

            for (int32_t tileX = 0; tileX < sourceWidth; tileX += 4) {
                int32_t deltaX = tileX - sourceWidth / 2;
                int32_t deltaY = tileY - sourceHeight / 2;
                int32_t cosA = Math_Cosines[angleA];
                int32_t cosB = Math_Cosines[angleB];
                int32_t rotatedY = Fixed_Down(cosB, deltaY) + Fixed_Down(cosA, deltaX);
                int32_t rotatedX = Fixed_Down(cosB, deltaX) - Fixed_Down(cosA, deltaY);

                int32_t left = tileX < 0 ? 0 : tileX;
                int32_t top = tileY < 0 ? 0 : tileY;
                int32_t tileW = 4;
                if (left + 4 > sourceWidth) {
                    tileW = sourceWidth - left;
                }
                int32_t tileH = 4;
                if (top + 4 > sourceHeight) {
                    tileH = sourceHeight - top;
                }

                int32_t rect[4];
                WIN32(SetRect, rect, left, top, left + tileW, top + tileH);

                uint32_t x = (uint32_t)left - (uint32_t)deltaX + (uint32_t)rotatedX + destX;
                uint32_t y = (uint32_t)top - (uint32_t)deltaY + (uint32_t)rotatedY + destY;

                switch (mode) {
                case 0:
                    CALL_THIS(((uint32_t *)*(uint32_t *)target)[3], target, source, x, y, rect, 0, arg8);
                    break;
                case 1:
                    CALL_THIS(((uint32_t *)*(uint32_t *)target)[2], target, source, x, y, rect, 0, arg8);
                    break;
                case 2:
                    CALL_THIS(((uint32_t *)*(uint32_t *)target)[8], target, source, x, y, arg7, rect, 0, arg8);
                    break;
                case 3:
                    CALL_THIS(((uint32_t *)*(uint32_t *)target)[19], target, source, x, y, rect, 0, arg8);
                    break;
                }
            }
        }
    }

    return 0;
}
