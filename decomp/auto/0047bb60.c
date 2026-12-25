#include "../decomp.h"

/* copies a game struct (9 dwords, a pointer-vector, two small vectors, and trailing fields) from src into this */
GAME_FN(0x47bb60, THISCALL, uint32_t, JapaneseText_SetStyle, (uint8_t *self, uint8_t *src)) {
    uint8_t *dstVec = self - 0x390;
    uint8_t *srcVec = src + 0x28;
    uint32_t scount, dcount;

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
        uint32_t sf0 = *(uint32_t *)(srcVec + 4);
        if (sf0 == 0) {
            scount = 0;
        } else {
            scount = (uint32_t)((int32_t)(*(uint32_t *)(srcVec + 8) - sf0) >> 2);
        }

        uint32_t df0 = *(uint32_t *)(dstVec + 4);
        if (df0 == 0) {
            dcount = 0;
        } else {
            dcount = (uint32_t)((int32_t)(*(uint32_t *)(dstVec + 8) - df0) >> 2);
        }

        if (scount > dcount) {
            uint32_t sc = (uint32_t)CALL(Vector_Size, srcVec);
            uint32_t cap = (uint32_t)CALL(Vector_Capacity, dstVec);
            if (sc > cap) {
                uint32_t dlast = *(uint32_t *)(dstVec + 8);
                uint32_t dfirst = *(uint32_t *)(dstVec + 4);
                CALL_THIS(AT_Vector8_DestroyNothing, dstVec, dfirst, dlast);
                CALL(Mem_Free, *(uint32_t *)(dstVec + 4));
                int32_t n = (int32_t)CALL(Vector_Size, srcVec);
                if (n < 0) {
                    n = 0;
                }
                uint32_t newbuf = (uint32_t)CALL(Mem_Alloc, (uint32_t)n * 4);
                *(uint32_t *)(dstVec + 4) = newbuf;
                uint32_t sl = *(uint32_t *)(srcVec + 8);
                uint32_t sf = *(uint32_t *)(srcVec + 4);
                uint32_t end = (uint32_t)CALL_THIS(AT_Vector_CopyDwordsTo, dstVec, sf, sl, newbuf);
                *(uint32_t *)(dstVec + 8) = end;
                *(uint32_t *)(dstVec + 0xc) = end;
            } else {
                uint32_t sf1 = *(uint32_t *)(srcVec + 4);
                uint32_t dsz = (uint32_t)CALL(Vector_Size, dstVec);
                uint32_t df = *(uint32_t *)(dstVec + 4);
                uint32_t sf2 = *(uint32_t *)(srcVec + 4);
                uint32_t mid = sf1 + dsz * 4;
                CALL(Vector_CopyDwords, sf2, mid, df);
                uint32_t dlast = *(uint32_t *)(dstVec + 8);
                uint32_t slast = *(uint32_t *)(srcVec + 8);
                CALL_THIS(AT_Vector_CopyDwordsTo, dstVec, mid, slast, dlast);
                uint32_t sc2 = (uint32_t)CALL(Vector_Size, srcVec);
                *(uint32_t *)(dstVec + 8) = *(uint32_t *)(dstVec + 4) + sc2 * 4;
            }
        } else {
            uint32_t sl = *(uint32_t *)(srcVec + 8);
            uint32_t sf = *(uint32_t *)(srcVec + 4);
            uint32_t copyend = (uint32_t)CALL(Vector_CopyDwords, sf, sl, df0);
            uint32_t dlast = *(uint32_t *)(dstVec + 8);
            CALL_THIS(AT_Vector8_DestroyNothing, dstVec, copyend, dlast);
            uint32_t sc2 = (uint32_t)CALL(Vector_Size, srcVec);
            *(uint32_t *)(dstVec + 8) = *(uint32_t *)(dstVec + 4) + sc2 * 4;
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
