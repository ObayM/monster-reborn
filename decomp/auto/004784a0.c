#include "../types/std.h"

/* vector<16-byte ref element>::insert(pos, const value&): returns a pointer to the inserted element */
GAME_FN(0x4784a0, THISCALL, uint32_t, Vector_InsertTileRef, (Vector *self, uint8_t *pos, SharedRef *val)) {
    uint8_t *first = self->first;
    uint8_t *last = self->last;
    int32_t index = ((int32_t)(pos - first)) >> 4;

    if ((uint32_t)(((int32_t)(self->end - last)) >> 4) >= 1) {
        if ((uint32_t)(((int32_t)(last - pos)) >> 4) >= 1) {
            /* pos sits inside the data: shift the tail one element up, then write the value at pos */
            CALL_THIS(AT_Vector_CopyTileRefs, self, last - 0x10, last, last);
            CALL(Vector_AssignRefsBackward, pos, self->last - 0x10, self->last);
            CALL(SharedRef_FillRange, pos, pos + 0x10, val);
        } else {
            /* pos is at or past the end: shift the tail one element up from pos, fill the gap, write the value */
            CALL_THIS(AT_Vector_CopyTileRefs, self, pos, last, pos + 0x10);
            uint8_t *grown_last = self->last;
            int32_t fill_count = 1 - (((int32_t)(grown_last - pos)) >> 4);
            CALL_THIS(AT_Vector_FillTileRefs, self, grown_last, (uint32_t)fill_count, val);
            CALL(SharedRef_FillRange, pos, self->last, val);
        }
        self->last = self->last + 0x10;
        return (uint32_t)(index * 0x10) + (uint32_t)self->first;
    }

    /* no room left: allocate a bigger buffer and copy everything over */
    int32_t growth;
    if (first == 0 || (uint32_t)(growth = ((int32_t)(last - first)) >> 4) <= 1) {
        growth = 1;
    }
    int32_t count = (first == 0) ? 0 : (((int32_t)(last - first)) >> 4);
    int32_t total = count + growth;
    int32_t alloc_count = total;
    if (alloc_count < 0) alloc_count = 0;
    uint8_t *buffer = (uint8_t *)CALL(Mem_Alloc, (uint32_t)(alloc_count << 4));
    uint8_t *dest = buffer;
    uint8_t *src = self->first;
    while (src != pos) {
        CALL(SharedRef_CopyTile, dest, src);
        src += 0x10;
        dest += 0x10;
    }
    CALL(SharedRef_CopyTile, dest, val);
    dest += 0x10;
    CALL_THIS(AT_Vector_CopyTileRefs, self, pos, self->last, dest);
    CALL_THIS(AT_Vector_DestroyRefs, self, self->first, self->last);
    CALL(Mem_Free, self->first);
    self->end = buffer + (total << 4);
    uint32_t kept = CALL(Vector_CountRefs, self);
    self->first = buffer;
    self->last = buffer + (kept + 1) * 0x10;
    return (uint32_t)(index * 0x10) + (uint32_t)buffer;
}
