#include "../types/std.h"

/* vector-style insert of one 16-byte element at pos, growing the buffer when full; returns pointer to inserted slot */
GAME_FN(0x477fa0, THISCALL, uint32_t, Vector_InsertArrayRef, (Vector *self, uint32_t pos, uint32_t val)) {
    uint32_t begin = FIELD(uint32_t, self, 4);
    uint32_t end = FIELD(uint32_t, self, 8);
    uint32_t cap = FIELD(uint32_t, self, 0xc);
    int32_t idx = ((int32_t)(pos - begin)) >> 4;

    if ((uint32_t)(((int32_t)(cap - end)) >> 4) >= 1) {
        if ((uint32_t)(((int32_t)(end - pos)) >> 4) < 1) {
            /* pos sits at or past the last element: move the tail up and fill the gap before the new end */
            CALL(Vector_CopyArrayRefs, pos, end, pos + 0x10);
            uint32_t newEnd = FIELD(uint32_t, self, 8);
            CALL(Vector_FillArrayRefs, newEnd, 1 - (((int32_t)(newEnd - pos)) >> 4), val);
            CALL(SharedRef_FillRange, pos, FIELD(uint32_t, self, 8), val);
        } else {
            /* shift everything from pos to the end up by one slot */
            CALL(Vector_CopyArrayRefs, end - 0x10, end, end);
            uint32_t newEnd = FIELD(uint32_t, self, 8);
            CALL(Vector_AssignRefsBackward, pos, newEnd - 0x10, newEnd);
            CALL(SharedRef_FillRange, pos, pos + 0x10, val);
        }
        FIELD(uint32_t, self, 8) = FIELD(uint32_t, self, 8) + 0x10;
        return ((uint32_t)idx << 4) + FIELD(uint32_t, self, 4);
    }

    uint32_t grow;
    if (begin == 0 || (grow = (uint32_t)(((int32_t)(end - begin)) >> 4)) <= 1) {
        grow = 1;
    }
    int32_t count = (begin == 0) ? 0 : (((int32_t)(end - begin)) >> 4);
    int32_t total = count + (int32_t)grow;
    int32_t bytes = (total < 0) ? 0 : total;

    uint32_t newBuf = CALL(Mem_Alloc, (uint32_t)bytes << 4);
    uint32_t out = newBuf;
    for (uint32_t src = FIELD(uint32_t, self, 4); src != pos; src += 0x10) {
        CALL(SharedRef_CopyArray, out, src);
        out += 0x10;
    }
    CALL(SharedRef_CopyArray, out, val);
    out += 0x10;
    CALL(Vector_CopyArrayRefs, pos, FIELD(uint32_t, self, 8), out);
    CALL(Vector_DestroyRefs, FIELD(uint32_t, self, 4), FIELD(uint32_t, self, 8));
    CALL(Mem_Free, FIELD(uint32_t, self, 4));
    FIELD(uint32_t, self, 0xc) = ((uint32_t)total << 4) + newBuf;
    uint32_t refs = CALL(Vector_CountRefs, self);
    FIELD(uint32_t, self, 4) = newBuf;
    FIELD(uint32_t, self, 8) = ((refs + 1) << 4) + newBuf;
    return ((uint32_t)idx << 4) + newBuf;
}
