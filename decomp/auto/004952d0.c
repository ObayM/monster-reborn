#include "../decomp.h"

static uint32_t rd32_4952d0(uint32_t addr) {
    return *(uint32_t *)(uintptr_t)addr;
}
static void wr32_4952d0(uint32_t addr, uint32_t val) {
    *(uint32_t *)(uintptr_t)addr = val;
}

/* Draws the source through a map of per pixel offsets. */
GAME_FN(0x4952d0, THISCALL, uint32_t, Canvas_DrawDistorted,
        (uint32_t self, uint32_t arg1, uint32_t arg2, uint32_t arg3,
         uint32_t arg4, uint32_t arg5, uint32_t arg6))
{
    uint32_t s5_0, s5_1;

    if (arg5 == 0) {
        s5_0 = 0;
        s5_1 = 0;
    } else {
        s5_0 = rd32_4952d0(arg5);
        s5_1 = rd32_4952d0(arg5 + 4);
    }

    if (CALL(Canvas_ClipBlit, self, arg1, arg3, arg4, arg5, 0, arg6) != 0)
        return 0;

    uint32_t v84 = rd32_4952d0(self + 0x84);
    uint32_t v80 = rd32_4952d0(self + 0x80);
    uint32_t v20 = rd32_4952d0(self + 0x20);
    uint32_t arg1_8 = rd32_4952d0(arg1 + 8);
    uint32_t typeRowBase = rd32_4952d0(arg1_8 + 0x20);
    uint32_t v78 = rd32_4952d0(self + 0x78);
    uint32_t v68 = rd32_4952d0(self + 0x68);
    uint32_t v7c = rd32_4952d0(self + 0x7c);
    uint32_t v6c = rd32_4952d0(self + 0x6c);

    uint32_t ret0 = CALL(DistortMap_GetData, arg2);

    uint32_t diffA = s5_0 - v68;
    uint32_t diffB = s5_1 - v6c;

    uint32_t r = v7c;
    if ((int32_t)r < (int32_t)v84) {
        uint32_t srcItemOffset = diffA << 3;
        uint32_t srcArrayPtr = ret0 + (diffB << 2);
        uint32_t destRowPtrArray = v20 + (v7c << 2);
        uint32_t c6c_7c = v6c - v7c;
        uint32_t c68_78 = v68 - v78;

        do {
            uint32_t destRowPtr = rd32_4952d0(destRowPtrArray);
            uint32_t srcItems = rd32_4952d0(srcArrayPtr) + srcItemOffset;

            uint32_t j = v78;
            if ((int32_t)j < (int32_t)v80) {
                uint32_t itemPtr = srcItems;
                do {
                    uint32_t item1 = rd32_4952d0(itemPtr + 4);
                    uint32_t firstIdx = item1 + c6c_7c + r;
                    uint32_t item0 = rd32_4952d0(itemPtr);
                    uint32_t secondIdx = item0 + c68_78 + j;
                    uint32_t rowBase = rd32_4952d0(typeRowBase + (firstIdx << 2));
                    uint32_t val = rd32_4952d0(rowBase + (secondIdx << 2));

                    wr32_4952d0(destRowPtr + (j << 2), val);

                    itemPtr += 8;
                    j++;
                } while ((int32_t)j < (int32_t)v80);
            }

            r++;
            destRowPtrArray += 4;
            srcArrayPtr += 4;
        } while ((int32_t)r < (int32_t)v84);
    }

    return 0;
}
