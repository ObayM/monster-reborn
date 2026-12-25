#include "../decomp.h"

/* Copies a rectangle of pixels from a source surface to the destination surface, applying a 24-bit mask. */
GAME_FN(0x4a0d40, THISCALL, uint32_t, Canvas_DrawRgb, (uint8_t *self, uint8_t *arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)) {
    uint32_t field8 = FIELD(uint32_t, arg1, 8);
    uint32_t iVar6;
    uint32_t width;
    uint32_t height;
    uint32_t srcAdj;
    uint32_t dstAdj;
    uint32_t src;
    uint32_t dst;
    uint32_t mask;

    if (CALL(Canvas_ClipBlit, self, arg1, arg2, arg3, arg4, arg5, arg6) != 0) {
        return 0;
    }

    iVar6 = FIELD(uint32_t, (uint8_t *)field8, 0x28);
    width = FIELD(uint32_t, self, 0x80) - FIELD(uint32_t, self, 0x78);
    height = FIELD(uint32_t, self, 0x84) - FIELD(uint32_t, self, 0x7c);

    dstAdj = FIELD(uint32_t, self, 0x28) - (width << 2);
    srcAdj = iVar6 - (FIELD(uint32_t, self, 0x70) << 2) + (FIELD(uint32_t, self, 0x68) << 2);

    src = FIELD(uint32_t, self, 0x6c) * iVar6
        + FIELD(uint32_t, (uint8_t *)field8, 8)
        + (FIELD(uint32_t, self, 0x68) << 2);

    dst = FIELD(uint32_t, self, 0x28) * FIELD(uint32_t, self, 0x7c)
        + (FIELD(uint32_t, self, 0x78) << 2)
        + FIELD(uint32_t, self, 8);

    mask = 0xffffff;

    if (FIELD(uint8_t, self, 0x89) == 1) {
        uint32_t rows = height;
        uint32_t cols;
        do {
            cols = width;
            do {
                uint32_t v = *(uint32_t *)src;
                dst += 4;
                v &= mask;
                src += 4;
                *(uint32_t *)(dst - 4) = v;
            } while (--cols != 0);
            dst += dstAdj;
            src += srcAdj;
        } while (--rows != 0);
    } else {
        uint32_t colAccBase = FIELD(uint32_t, self, 0x8c);
        uint32_t colAccAdd = FIELD(uint32_t, self, 0x90);
        uint32_t colAccSub = FIELD(uint32_t, self, 0x94);
        uint32_t srcColStep = FIELD(uint32_t, self, 0x98) << 2;
        uint32_t rowAcc = FIELD(uint32_t, self, 0x9c);
        uint32_t rowAccAdd = FIELD(uint32_t, self, 0xa0);
        uint32_t rowAccSub = FIELD(uint32_t, self, 0xa4);
        uint32_t srcRowStep = FIELD(uint32_t, self, 0xa8) * iVar6;
        uint32_t rows = height;
        uint32_t cols;

        do {
            uint32_t rowStart = src;
            uint32_t colAcc = colAccBase;
            cols = width;
            do {
                uint32_t v = *(uint32_t *)src;
                src += srcColStep;
                v &= mask;
                *(uint32_t *)dst = v;
                dst += 4;

                {
                    uint32_t sum = colAcc + colAccAdd;
                    if (sum < colAcc) {
                        src += 4;
                        colAcc = sum - colAccSub;
                    } else {
                        colAcc = sum;
                    }
                }
            } while (--cols != 0);

            src = rowStart + srcRowStep;
            dst += dstAdj;

            {
                uint32_t sum = rowAcc + rowAccAdd;
                if (sum < rowAcc) {
                    src += iVar6;
                    rowAcc = sum - rowAccSub;
                } else {
                    rowAcc = sum;
                }
            }
        } while (--rows != 0);
    }

    return 0;
}
