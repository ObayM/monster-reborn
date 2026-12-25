#include "../decomp.h"

/* copies a game struct (9 dwords, a pointer-vector, two small vectors, and trailing fields) from src into this */
GAME_FN(0x47bb60, THISCALL, uint32_t, JapaneseText_SetStyle, (uint8_t *self, uint8_t *src)) {
    uint8_t *dstVec = self - 0x390;
    uint8_t *srcVec = src + 0x28;
    uint32_t srcCount, dstCount;

    *(uint32_t *)(self - 0x3b4) = *(uint32_t *)(src + 0x04);
    *(uint32_t *)(self - 0x3b0) = *(uint32_t *)(src + 0x08);
    *(uint32_t *)(self - 0x3ac) = *(uint32_t *)(src + 0x0c);
    *(uint32_t *)(self - 0x3a8) = *(uint32_t *)(src + 0x10);
    *(uint32_t *)(self - 0x3a4) = *(uint32_t *)(src + 0x14);
    *(uint32_t *)(self - 0x3a0) = *(uint32_t *)(src + 0x18);
    *(uint32_t *)(self - 0x39c) = *(uint32_t *)(src + 0x1c);
    *(uint32_t *)(self - 0x398) = *(uint32_t *)(src + 0x20);
    *(uint32_t *)(self - 0x394) = *(uint32_t *)(src + 0x24);

    if (dstVec != srcVec) {
        uint32_t srcFirst = *(uint32_t *)(srcVec + 4);
        if (srcFirst == 0) {
            srcCount = 0;
        } else {
            srcCount = (uint32_t)((int32_t)(*(uint32_t *)(srcVec + 8) - srcFirst) >> 2);
        }

        uint32_t dstFirst = *(uint32_t *)(dstVec + 4);
        if (dstFirst == 0) {
            dstCount = 0;
        } else {
            dstCount = (uint32_t)((int32_t)(*(uint32_t *)(dstVec + 8) - dstFirst) >> 2);
        }

        if (srcCount > dstCount) {
            uint32_t srcSize = (uint32_t)CALL(Vector_Size, srcVec);
            uint32_t room = (uint32_t)CALL(Vector_Capacity, dstVec);
            if (srcSize > room) {
                uint8_t *dstLast = (uint8_t *)*(uint32_t *)(dstVec + 8);
                uint8_t *dstFirstOld = (uint8_t *)*(uint32_t *)(dstVec + 4);
                CALL_THIS(AT_Vector8_DestroyNothing, dstVec, dstFirstOld, dstLast);
                CALL(Mem_Free, *(uint32_t *)(dstVec + 4));
                int32_t count = (int32_t)CALL(Vector_Size, srcVec);
                if (count < 0) {
                    count = 0;
                }
                uint8_t *newWords = (uint8_t *)CALL(Mem_Alloc, (uint32_t)count * 4);
                *(uint32_t *)(dstVec + 4) = (uint32_t)newWords;
                uint8_t *srcLast = (uint8_t *)*(uint32_t *)(srcVec + 8);
                uint8_t *srcFirst2 = (uint8_t *)*(uint32_t *)(srcVec + 4);
                uint8_t *copied = (uint8_t *)CALL_THIS(AT_Vector_CopyDwordsTo, dstVec, srcFirst2, srcLast, newWords);
                *(uint32_t *)(dstVec + 8) = (uint32_t)copied;
                *(uint32_t *)(dstVec + 0xc) = (uint32_t)copied;
            } else {
                uint8_t *srcFirst2 = (uint8_t *)*(uint32_t *)(srcVec + 4);
                uint32_t dstSize = (uint32_t)CALL(Vector_Size, dstVec);
                uint8_t *dstFirst2 = (uint8_t *)*(uint32_t *)(dstVec + 4);
                uint8_t *mid = srcFirst2 + dstSize * 4;
                CALL(Vector_CopyDwords, *(uint32_t *)(srcVec + 4), mid, dstFirst2);
                uint8_t *dstLast = (uint8_t *)*(uint32_t *)(dstVec + 8);
                uint8_t *srcLast = (uint8_t *)*(uint32_t *)(srcVec + 8);
                CALL_THIS(AT_Vector_CopyDwordsTo, dstVec, mid, srcLast, dstLast);
                uint32_t srcSize = (uint32_t)CALL(Vector_Size, srcVec);
                *(uint32_t *)(dstVec + 8) = *(uint32_t *)(dstVec + 4) + srcSize * 4;
            }
        } else {
            uint8_t *srcLast = (uint8_t *)*(uint32_t *)(srcVec + 8);
            uint8_t *srcFirst2 = (uint8_t *)*(uint32_t *)(srcVec + 4);
            uint8_t *copied = (uint8_t *)CALL(Vector_CopyDwords, srcFirst2, srcLast, dstFirst);
            uint8_t *dstLast = (uint8_t *)*(uint32_t *)(dstVec + 8);
            CALL_THIS(AT_Vector8_DestroyNothing, dstVec, copied, dstLast);
            uint32_t srcSize = (uint32_t)CALL(Vector_Size, srcVec);
            *(uint32_t *)(dstVec + 8) = *(uint32_t *)(dstVec + 4) + srcSize * 4;
        }
    }

    CALL(Vector_AssignDwords, self - 0x380, src + 0x38);
    CALL(Vector_AssignDwords, self - 0x370, src + 0x48);

    *(uint8_t *)(self - 0x360) = *(uint8_t *)(src + 0x58);
    *(uint8_t *)(self - 0x35f) = *(uint8_t *)(src + 0x59);
    *(uint8_t *)(self - 0x35e) = *(uint8_t *)(src + 0x5a);
    *(uint8_t *)(self - 0x35d) = *(uint8_t *)(src + 0x5b);
    *(uint32_t *)(self - 0x35c) = *(uint32_t *)(src + 0x5c);
    *(uint32_t *)(self - 0x358) = *(uint32_t *)(src + 0x60);
    *(uint32_t *)(self - 0x354) = *(uint32_t *)(src + 0x64);
    *(uint32_t *)(self - 0x350) = *(uint32_t *)(src + 0x68);
    uint32_t last = *(uint32_t *)(src + 0x6c);
    *(uint32_t *)(self - 0x34c) = last;
    return last;
}
