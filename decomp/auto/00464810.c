#include "../types/deck_table.h"

/* std::vector<SharedRef>::reserve for one of the rows */
GAME_FN(0x464810, THISCALL, void, DeckTable_ReserveRow, (DeckTable *self, int32_t row, uint32_t room)) {
    Vector *refs = (Vector *)((uint32_t)(row + 2) * sizeof(Vector) + (uint32_t)self);    /* &self->rows[row] */
    uint32_t capacity = 0;
    if (refs->first != 0)
        capacity = (uint32_t)((int32_t)((uint32_t)refs->end - (uint32_t)refs->first) >> 4);
    if (capacity >= room)
        return;

    uint32_t fresh = CALL(Mem_Alloc, ((int32_t)room < 0 ? 0 : room) << 4);
    uint32_t end = (uint32_t)refs->last;
    uint32_t ref = (uint32_t)refs->first;
    uint32_t to = fresh;
    for (; ref != end; ref += sizeof(SharedRef), to += sizeof(SharedRef))
        CALL(SharedRef_CopyTile, to, ref);
    end = (uint32_t)refs->last;
    for (ref = (uint32_t)refs->first; ref != end; ref += sizeof(SharedRef)) {
        uint32_t vtbl = FIELD(uint32_t, ref, 0);
        CALL_THIS(vtbl ? FIELD(uint32_t, vtbl, 0) : 0, ref, 0);
    }
    CALL(Mem_Free, refs->first);

    uint32_t old = (uint32_t)refs->first;
    refs->end = (uint8_t *)((room << 4) + fresh);
    if (old == 0) {
        refs->first = (uint8_t *)fresh;
        refs->last = (uint8_t *)fresh;
        return;
    }
    uint32_t size = (uint32_t)((int32_t)((uint32_t)refs->last - old) >> 4);
    refs->first = (uint8_t *)fresh;
    refs->last = (uint8_t *)((size << 4) + fresh);
}
