#include "../types/std.h"

/* vector insert for 16-byte effect refs: puts ref at pos, growing the buffer when it's full, and returns the inserted element */
GAME_FN(0x40c3e0, THISCALL, uint32_t, Vector_InsertEffectRef, (Vector *self, uint32_t pos, uint32_t ref)) {
    uint32_t first = (uint32_t)self->first;
    uint32_t last = (uint32_t)self->last;
    uint32_t capacity_end = (uint32_t)self->end;
    int32_t index = ((int32_t)(pos - first)) >> 4;
    int32_t room = ((int32_t)(capacity_end - last)) >> 4;

    if ((uint32_t)room >= 1) {
        int32_t after = ((int32_t)(last - pos)) >> 4;
        if ((uint32_t)after >= 1) {
            /* there are elements behind pos: move them back one slot and drop ref into the gap */
            CALL_THIS(AT_Vector_CopyEffectRefs, self, last - 0x10, last, last);
            CALL(Vector_AssignRefsBackward, pos, (uint32_t)self->last - 0x10, (uint32_t)self->last);
            CALL(SharedRef_FillRange, pos, pos + 0x10, ref);
        } else {
            /* pos is the end of the elements: move them forward one slot and append ref */
            CALL_THIS(AT_Vector_CopyEffectRefs, self, pos, last, pos + 0x10);
            CALL_THIS(AT_SharedRef_FillEffect, self, (uint32_t)self->last,
                      (uint32_t)(1 - (((int32_t)((uint32_t)self->last - pos)) >> 4)), ref);
            CALL(SharedRef_FillRange, pos, (uint32_t)self->last, ref);
        }
        self->last = (uint8_t *)((uint32_t)self->last + 0x10);
        return (uint32_t)index * 16 + (uint32_t)self->first;
    }

    /* the buffer is full: build a new one with room for the count doubled, at least one more */
    int32_t grow;
    if (first == 0) {
        grow = 1;
    } else {
        grow = ((int32_t)(last - first)) >> 4;
        if (!((uint32_t)grow > 1)) grow = 1;
    }
    int32_t count;
    if (first == 0) count = 0;
    else count = ((int32_t)(last - first)) >> 4;
    int32_t total = count + grow;
    int32_t size = total;
    if (size < 0) size = 0;
    uint32_t memory = CALL(Mem_Alloc, (uint32_t)size << 4);

    uint32_t dst = memory;
    for (uint32_t p = (uint32_t)self->first; p != pos; p += 0x10) {
        CALL(SharedRef_CopyEffect, dst, p);
        dst += 0x10;
    }
    CALL(SharedRef_CopyEffect, dst, ref);
    dst += 0x10;
    CALL_THIS(AT_Vector_CopyEffectRefs, self, pos, (uint32_t)self->last, dst);
    CALL_THIS(AT_Vector_DestroyRefs, self, (uint32_t)self->first, (uint32_t)self->last);
    CALL(Mem_Free, (uint32_t)self->first);
    self->end = (uint8_t *)((uint32_t)total * 16 + memory);
    int32_t kept = (int32_t)CALL(Vector_CountRefs, self);
    self->first = (uint8_t *)memory;
    self->last = (uint8_t *)((uint32_t)(kept + 1) * 16 + memory);
    return (uint32_t)index * 16 + memory;
}
