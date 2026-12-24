#include "../decomp.h"

static int32_t sar16_32(uint32_t v) {
    uint32_t r = v >> 16;
    if (v & 0x80000000u) r |= 0xffff0000u;
    return (int32_t)r;
}

/* draws a clipped, rotated and tiled rectangle using the target object's vtable */
GAME_FN(0x55a7d0, CDECLCALL, uint32_t, sub_55a7d0, (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, int32_t count, uint32_t arg6, uint32_t arg7, uint32_t arg8)) {
    int32_t dimA = 0;
    int32_t dimB = 0;
    uint32_t phase;
    int32_t outerIndex;

    if (count <= 0) {
        return 0;
    }

    if (count >= 0x100 && arg6 <= 3u) {
        switch (arg6) {
        case 0:
            return CALL_THIS(((uint32_t *)*(uint32_t *)arg1)[3], arg1,
                             arg2, arg3, arg4, 0u, 0u, arg8);
        case 1:
            return CALL_THIS(((uint32_t *)*(uint32_t *)arg1)[2], arg1,
                             arg2, arg3, arg4, 0u, 0u, arg8);
        case 2:
            return CALL_THIS(((uint32_t *)*(uint32_t *)arg1)[8], arg1,
                             arg2, arg3, arg4, arg7, 0u, 0u, arg8);
        case 3:
            return CALL_THIS(((uint32_t *)*(uint32_t *)arg1)[19], arg1,
                             arg2, arg3, arg4, 0u, 0u, arg8);
        }
    }

    CALL_THIS(((uint32_t *)*(uint32_t *)arg2)[14], arg2, &dimA, &dimB);
    CALL_CDECL(0x558bc0);

    phase = ((uint32_t)0x100u - (uint32_t)count) << 1;

    if (dimB <= 0) {
        return 0;
    }

    outerIndex = 0;
    while (outerIndex < dimB) {
        int32_t innerIndex = 0;

        if (dimA > 0) {
            uint32_t indexA = (phase - 0x80u) & 0x1ffu;
            uint32_t indexB = phase & 0x1ffu;

            while (innerIndex < dimA) {
                int32_t innerDelta = innerIndex - dimA / 2;
                int32_t outerDelta = outerIndex - dimB / 2;
                const int32_t *table = (const int32_t *)0xa52ee8;
                int32_t a = table[indexA];
                int32_t b = table[indexB];
                int32_t v1;
                int32_t v2;
                int32_t xLeft;
                int32_t yTop;
                int32_t width;
                int32_t height;
                uint32_t x;
                uint32_t y;
                int32_t rect[4];

                v1 = (int32_t)((uint32_t)sar16_32((uint32_t)b * (uint32_t)outerDelta) +
                               (uint32_t)sar16_32((uint32_t)a * (uint32_t)innerDelta));
                v2 = (int32_t)((uint32_t)sar16_32((uint32_t)b * (uint32_t)innerDelta) -
                               (uint32_t)sar16_32((uint32_t)a * (uint32_t)outerDelta));

                xLeft = innerIndex < 0 ? 0 : innerIndex;
                yTop = outerIndex < 0 ? 0 : outerIndex;

                width = 4;
                if (xLeft + 4 > dimA) {
                    width = dimA - xLeft;
                }

                height = 4;
                if (yTop + 4 > dimB) {
                    height = dimB - yTop;
                }

                CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                         rect, xLeft, yTop, xLeft + width, yTop + height);

                x = (uint32_t)xLeft - (uint32_t)innerDelta + (uint32_t)v2 + arg3;
                y = (uint32_t)yTop - (uint32_t)outerDelta + (uint32_t)v1 + arg4;

                switch (arg6) {
                case 0:
                    CALL_THIS(((uint32_t *)*(uint32_t *)arg1)[3], arg1,
                              arg2, x, y, rect, 0u, arg8);
                    break;
                case 1:
                    CALL_THIS(((uint32_t *)*(uint32_t *)arg1)[2], arg1,
                              arg2, x, y, rect, 0u, arg8);
                    break;
                case 2:
                    CALL_THIS(((uint32_t *)*(uint32_t *)arg1)[8], arg1,
                              arg2, x, y, arg7, rect, 0u, arg8);
                    break;
                case 3:
                    CALL_THIS(((uint32_t *)*(uint32_t *)arg1)[19], arg1,
                              arg2, x, y, rect, 0u, arg8);
                    break;
                }

                innerIndex += 4;
            }
        }

        outerIndex += 4;
    }

    return 0;
}
