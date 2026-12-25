#include "../types/std.h"

/* vector-style insert of one 16-byte element at pos, growing the buffer when full; returns pointer to inserted slot */
GAME_FN(0x477fa0, THISCALL, uint32_t, Vector_InsertArrayRef, (Vector *self, uint32_t pos, uint32_t val)) {
    uint32_t first = (uint32_t)self->first;
    uint32_t last = (uint32_t)self->last;
    uint32_t capacity = (uint32_t)self->end;
    int32_t idx = ((int32_t)(pos - first)) >> 4;

    if ((uint32_t)(((int32_t)(capacity - last)) >> 4) >= 1) {
        if ((uint32_t)(((int32_t)(last - pos)) >> 4) < 1) {
            /* pos sits at or past the last element: move the tail up and fill the gap before the new end */
            CALL(Vector_CopyArrayRefs, pos, last, pos + 0x10);
            uint32_t newLast = (uint32_t)self->last;
            CALL(Vector_FillArrayRefs, newLast, 1 - (((int32_t)(newLast - pos)) >> 4), val);
            CALL(SharedRef_FillRange, pos, self->last, val);
        } else {
            /* shift everything from pos to the end up by one slot */
            CALL(Vector_CopyArrayRefs, last - 0x10, last, last);
            uint32_t newLast = (uint32_t)self->last;
            CALL(Vector_AssignRefsBackward, pos, newLast - 0x10, newLast);
            CALL(SharedRef_FillRange, pos, pos + 0x10, val);
        }
        self->last = self->last + 0x10;
        return ((uint32_t)idx << 4) + (uint32_t)self->first;
    }

    uint32_t extra;
    if (first == 0 || (extra = (uint32_t)(((int32_t)(last - first)) >> 4)) <= 1) {
        extra = 1;
    }
    int32_t count = (first == 0) ? 0 : (((int32_t)(last - first)) >> 4);
    int32_t total = count + (int32_t)extra;
    int32_t bytes = (total < 0) ? 0 : total;

    uint32_t newFirst = CALL(Mem_Alloc, (uint32_t)bytes << 4);
    uint32_t out = newFirst;
    for (uint32_t src = (uint32_t)self->first; src != pos; src += 0x10) {
        CALL(SharedRef_CopyArray, out, src);
        out += 0x10;
    }
    CALL(SharedRef_CopyArray, out, val);
    out += 0x10;
    CALL(Vector_CopyArrayRefs, pos, (uint32_t)self->last, out);
    CALL(Vector_DestroyRefs, self->first, self->last);
    CALL(Mem_Free, (uint32_t)self->first);
    self->end = (uint8_t *)((uint32_t)total << 4) + newFirst;
    uint32_t refs = CALL(Vector_CountRefs, self);
    self->first = (uint8_t *)newFirst;
    self->last = (uint8_t *)(((uint32_t)refs + 1) << 4) + newFirst;
    return ((uint32_t)idx << 4) + newFirst;
}
