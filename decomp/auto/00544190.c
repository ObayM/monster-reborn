#include "../types/std.h"

/* vector<16-byte element>::insert(pos, const elem *val): returns pointer to inserted element */
GAME_FN(0x544190, THISCALL, uint32_t, Vector_InsertArchive, (Vector *self, uint8_t *pos, const void *value)) {
    uint8_t *first = self->first;
    uint8_t *last = self->last;
    uint8_t *capacity = self->end;
    int32_t index = ((int32_t)(pos - first)) >> 4;
    uint8_t *end;

    if ((((int32_t)(capacity - last)) >> 4) != 0) {
        if ((((int32_t)(last - pos)) >> 4) == 0) {
            /* pos is the last element: move it one slot up, then fill the hole */
            CALL(SharedRef_CopyArchiveRange, pos, last, pos + 0x10);
            end = self->last;
            CALL(SharedRef_ConstructArchives, end, 1 - (((int32_t)(end - pos)) >> 4), value);
            end = self->last;
            CALL(SharedRef_FillRange, pos, end, value);
        } else {
            /* shift the tail one slot up, then overwrite the slot at pos */
            CALL(SharedRef_CopyArchiveRange, last - 0x10, last, last);
            end = self->last;
            CALL(Vector_AssignRefsBackward, pos, end - 0x10, end);
            CALL(SharedRef_FillRange, pos, pos + 0x10, value);
        }
        self->last = self->last + 0x10;
        return (uint32_t)(index * 0x10) + (uint32_t)self->first;
    }

    /* no room left: allocate a bigger buffer and move everything over */
    uint32_t growth, size, count, alloc_count, moved;
    int32_t signed_count;
    if (first == NULL || (growth = (uint32_t)(((int32_t)(last - first)) >> 4)) <= 1) {
        growth = 1;
    }
    if (first == NULL) {
        size = 0;
    } else {
        size = (uint32_t)(((int32_t)(last - first)) >> 4);
    }
    count = size + growth;
    signed_count = (int32_t)count;
    alloc_count = (signed_count < 0) ? 0 : count;
    uint8_t *new_first = (uint8_t *)CALL(Mem_Alloc, alloc_count << 4);
    uint8_t *dst = new_first;
    for (uint8_t *src = self->first; src != pos; src += 0x10) {
        CALL(SharedRef_CopyArchive, dst, src);
        dst += 0x10;
    }
    CALL(SharedRef_CopyArchive, dst, value);
    dst += 0x10;
    CALL(SharedRef_CopyArchiveRange, pos, self->last, dst);
    CALL(Vector_DestroyRefs, self->first, self->last);
    CALL(Mem_Free, self->first);
    self->end = (count << 4) + new_first;
    moved = CALL(Vector_CountRefs, self);
    self->first = new_first;
    self->last = ((moved + 1) << 4) + new_first;
    return (uint32_t)(index * 0x10) + (uint32_t)new_first;
}
