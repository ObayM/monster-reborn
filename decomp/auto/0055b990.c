#include "../decomp.h"

/* Draws a source surface, either directly for large sizes or tiled in 4x4 cells with noise offsets */
GAME_FN(0x55b990, CDECLCALL, uint32_t, DrawDitherTiles_55b990,
        (uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3,
         int32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7))
{
    if (arg4 <= 0)
        return 0;

    if (arg4 >= 0x100 && arg5 <= 3) {
        switch (arg5) {
        case 0:
            return CALL_THIS(((uint32_t *)(*(uint32_t *)arg0))[3],
                             arg0, arg1, arg2, arg3, 0u, 0u, arg7);
        case 1:
            return CALL_THIS(((uint32_t *)(*(uint32_t *)arg0))[2],
                             arg0, arg1, arg2, arg3, 0u, 0u, arg7);
        case 2:
            return CALL_THIS(((uint32_t *)(*(uint32_t *)arg0))[8],
                             arg0, arg1, arg2, arg3, arg6, 0u, 0u, arg7);
        case 3:
            return CALL_THIS(((uint32_t *)(*(uint32_t *)arg0))[19],
                             arg0, arg1, arg2, arg3, 0u, 0u, arg7);
        }
    }

    uint8_t *gf = (uint8_t *)guest_frame();
    uint8_t *pRect = gf + 0x20;

    CALL_THIS(((uint32_t *)(*(uint32_t *)arg1))[14], arg1,
              (void *)(gf + 0x04), (void *)(gf + 0x0c));
    CALL_CDECL(0x558bc0);

    int32_t height = *(int32_t *)(gf + 0x0c);
    int32_t scale = (arg4 >> 1) + 1;

    *(int32_t *)(gf + 0x08) = 0;
    *(int32_t *)(gf + 0x10) = scale;

    if (height <= 0)
        return 0;

    for (;;) {
        int32_t width = *(int32_t *)(gf + 0x04);

        *(int32_t *)(gf + 0x44) = 0;

        if (width > 0) {
            int32_t y = *(int32_t *)(gf + 0x08);
            int32_t yq = y >> 2;

            *(int32_t *)(gf + 0x18) = yq * 13;
            *(int32_t *)(gf + 0x1c) = yq * 19;

            int32_t x = 0;
            while (x < width) {
                uint32_t table = GAME_VAR(uint32_t, 0x00a52eb4);
                int32_t divisor = *(int32_t *)(gf + 0x10);
                int32_t xq = x >> 2;

                uint32_t idx1 = ((uint32_t)(*(int32_t *)(gf + 0x18)) +
                                 (uint32_t)xq) & 0xffu;
                uint8_t b1 = ((uint8_t *)table)[idx1];
                int32_t num1 = (int32_t)b1 - 0x80;
                int32_t xoff = num1 / divisor;

                uint32_t idx2 = ((uint32_t)(*(int32_t *)(gf + 0x1c)) +
                                 (uint32_t)xq) & 0xffu;
                uint8_t b2 = ((uint8_t *)table)[idx2];
                int32_t num2 = (int32_t)b2 - 0x80;
                int32_t yoff = num2 / divisor;

                *(int32_t *)(gf + 0x34) = yoff;

                int32_t top = *(int32_t *)(gf + 0x08);
                int32_t left = x;

                if (left < 0)
                    left = 0;
                if (top < 0)
                    top = 0;

                int32_t cropW = 4;
                *(int32_t *)(gf + 0x14) = cropW;
                if (left + 4 > width) {
                    cropW = width - left;
                    *(int32_t *)(gf + 0x14) = cropW;
                }

                int32_t cropH = 4;
                if (top + 4 > *(int32_t *)(gf + 0x0c)) {
                    cropH = *(int32_t *)(gf + 0x0c) - top;
                }

                cropW = *(int32_t *)(gf + 0x14);

                CALL_STD(GAME_VAR(uint32_t, 0x5da2ac), (void *)pRect,
                         (uint32_t)left, (uint32_t)top,
                         (uint32_t)(left + cropW),
                         (uint32_t)(top + cropH));

                if (arg5 <= 3) {
                    uint32_t X = (uint32_t)left + (uint32_t)xoff + arg2;
                    uint32_t Y = (uint32_t)top + (uint32_t)yoff + arg3;

                    switch (arg5) {
                    case 0:
                        CALL_THIS(((uint32_t *)(*(uint32_t *)arg0))[3],
                                  arg0, arg1, X, Y, (void *)pRect, 0u, arg7);
                        break;
                    case 1:
                        CALL_THIS(((uint32_t *)(*(uint32_t *)arg0))[2],
                                  arg0, arg1, X, Y, (void *)pRect, 0u, arg7);
                        break;
                    case 2:
                        CALL_THIS(((uint32_t *)(*(uint32_t *)arg0))[8],
                                  arg0, arg1, X, Y, arg6, (void *)pRect, 0u, arg7);
                        break;
                    case 3:
                        CALL_THIS(((uint32_t *)(*(uint32_t *)arg0))[19],
                                  arg0, arg1, X, Y, (void *)pRect, 0u, arg7);
                        break;
                    }
                }

                x += 4;
                *(int32_t *)(gf + 0x44) = x;
            }
        }

        int32_t newY = *(int32_t *)(gf + 0x08) + 4;
        *(int32_t *)(gf + 0x08) = newY;

        if (newY >= *(int32_t *)(gf + 0x0c))
            break;
    }

    return 0;
}
