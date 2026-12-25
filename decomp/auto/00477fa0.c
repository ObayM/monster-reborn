#include "../decomp.h"

/* vector-style insert of one 16-byte element at pos, growing the buffer when full; returns pointer to inserted slot */
GAME_FN(0x477fa0, THISCALL, uint32_t, Vector_InsertArrayRef, (uint8_t *self, uint32_t pos, uint32_t val)) {
    uint32_t begin = FIELD(uint32_t, self, 4);
    uint32_t end = FIELD(uint32_t, self, 8);
    uint32_t cap = FIELD(uint32_t, self, 0xc);
    int32_t idx = ((int32_t)(pos - begin)) >> 4;

    if ((uint32_t)(((int32_t)(cap - end)) >> 4) >= 1) {
        if ((uint32_t)(((int32_t)(end - pos)) >> 4) < 1) {
            CALL(Vector_CopyArrayRefs, pos, end, pos + 0x10);
            uint32_t e = FIELD(uint32_t, self, 8);
            int32_t n = 1 - (((int32_t)(e - pos)) >> 4);
            CALL(Vector_FillArrayRefs, e, (uint32_t)n, val);
            CALL(SharedRef_FillRange, pos, FIELD(uint32_t, self, 8), val);
        } else {
            CALL(Vector_CopyArrayRefs, end - 0x10, end, end);
            uint32_t e = FIELD(uint32_t, self, 8);
            CALL(Vector_AssignRefsBackward, pos, e - 0x10, e);
            CALL(SharedRef_FillRange, pos, pos + 0x10, val);
        }
        FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + 0x10;
        return ((uint32_t)idx << 4) + FIELD(uint32_t, self, 4);
    }

    uint32_t grow;
    if (begin == 0 || (grow = (uint32_t)(((int32_t)(end - begin)) >> 4)) <= 1)
        grow = 1;
    int32_t cur = (begin == 0) ? 0 : (((int32_t)(end - begin)) >> 4);
    int32_t total = cur + (int32_t)grow;
    int32_t bytesCount = total;
    if (total < 0) bytesCount = 0;

    uint32_t nbuf = CALL(Mem_Alloc, (uint32_t)bytesCount << 4);
    uint32_t dst = nbuf;
    for (uint32_t src = FIELD(uint32_t, self, 4); src != pos; src += 0x10) {
        CALL(SharedRef_CopyArray, dst, src);
        dst += 0x10;
    }
    CALL(SharedRef_CopyArray, dst, val);
    dst += 0x10;
    CALL(Vector_CopyArrayRefs, pos, FIELD(uint32_t, self, 8), dst);
    CALL(Vector_DestroyRefs, FIELD(uint32_t, self, 4), FIELD(uint32_t, self, 8));
    CALL(Mem_Free, FIELD(uint32_t, self, 4));
    FIELD(uint32_t, self, 0xc) = ((uint32_t)total << 4) + nbuf;
    uint32_t r = CALL(Vector_CountRefs, self);
    FIELD(uint32_t, self, 4) = nbuf;
    FIELD(uint32_t, self, 8) = ((r + 1) << 4) + nbuf;
    return ((uint32_t)idx << 4) + nbuf;
}
