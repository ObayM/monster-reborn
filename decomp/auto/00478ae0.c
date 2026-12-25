#include "../types/std.h"

/* inserts a 16-byte shared-ref element into a vector at pos, growing the backing buffer when it is full; returns the inserted slot */
GAME_FN(0x478ae0, THISCALL, uint32_t, Vector_InsertPanelRef, (Vector *self, uint8_t *pos, void *ref)) {
    uint8_t *last = self->last;
    uint8_t *room = self->end;
    uint8_t *first = self->first;
    int32_t index = ((int32_t)pos - (int32_t)first) >> 4;
    int32_t spare = ((int32_t)room - (int32_t)last) >> 4;

    if ((uint32_t)spare >= 1) {
        int32_t after = ((int32_t)last - (int32_t)pos) >> 4;
        if ((uint32_t)after >= 1) {
            CALL_THIS(AT_Vector_CopyPanelRefs, self, last - 0x10, last, last);
            last = self->last;
            CALL(Vector_AssignRefsBackward, pos, last - 0x10, last);
            CALL(SharedRef_FillRange, pos, pos + 0x10, ref);
        } else {
            CALL_THIS(AT_Vector_CopyPanelRefs, self, pos, last, pos + 0x10);
            last = self->last;
            CALL_THIS(AT_Vector_FillPanelRefs, self, last, (uint32_t)(1 - (((int32_t)last - (int32_t)pos) >> 4)), ref);
            last = self->last;
            CALL(SharedRef_FillRange, pos, last, ref);
        }
        self->last = self->last + 0x10;
        return (uint32_t)index * 0x10 + (uint32_t)self->first;
    }

    uint32_t grow;
    int32_t count;
    int32_t newcap;
    uint32_t size;
    uint8_t *newbuf;
    uint8_t *dst;
    uint8_t *it;
    int32_t oldsize;

    if (first != 0) {
        grow = (uint32_t)(((int32_t)last - (int32_t)first) >> 4);
        if (grow <= 1) grow = 1;
    } else {
        grow = 1;
    }
    if (first != 0) {
        count = ((int32_t)last - (int32_t)first) >> 4;
    } else {
        count = 0;
    }
    count = (int32_t)((uint32_t)count + grow);
    newcap = count;
    if (count < 0) count = 0;
    size = (uint32_t)count << 4;

    newbuf = (uint8_t *)CALL(Mem_Alloc, size);
    dst = newbuf;
    it = self->first;
    while (it != pos) {
        CALL(SharedRef_CopyPanel, dst, it);
        it += 0x10;
        dst += 0x10;
    }
    CALL(SharedRef_CopyPanel, dst, ref);
    dst += 0x10;
    CALL_THIS(AT_Vector_CopyPanelRefs, self, pos, self->last, dst);
    CALL_THIS(AT_Vector_DestroyRefs, self, self->first, self->last);
    CALL(Mem_Free, self->first);
    self->end = newbuf + ((uint32_t)newcap << 4);
    oldsize = (int32_t)CALL(Vector_CountRefs, self);
    self->first = newbuf;
    self->last = newbuf + ((uint32_t)(oldsize + 1) << 4);
    return (uint32_t)index * 0x10 + (uint32_t)newbuf;
}
