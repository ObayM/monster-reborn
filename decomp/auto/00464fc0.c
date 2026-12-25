#include "../types/deck_table.h"

/* std::vector<SharedRef>::reserve */
static void Reserve(Vector *refs, uint32_t room) {
    uint32_t capacity = 0;
    if (refs->first != 0)
        capacity = (uint32_t)((int32_t)((uint32_t)refs->end - (uint32_t)refs->first) >> 4);
    if (capacity < room) {
        uint32_t fresh = CALL(Mem_Alloc, ((int32_t)room < 0 ? 0 : room) << 4);
        uint32_t end = (uint32_t)refs->last;
        uint32_t ref = (uint32_t)refs->first;
        uint32_t to = fresh;
        for (; ref != end; ref += sizeof(SharedRef), to += sizeof(SharedRef))
            CALL(SharedRef_CopyArray, to, ref);
        end = (uint32_t)refs->last;
        for (ref = (uint32_t)refs->first; ref != end; ref += sizeof(SharedRef))
            VCALL(ref, 0, 0);
        CALL(Mem_Free, refs->first);

        refs->end = (uint8_t *)((room << 4) + fresh);
        uint32_t size = 0;
        if (refs->first != 0)
            size = (uint32_t)((int32_t)((uint32_t)refs->last - (uint32_t)refs->first) >> 4);
        refs->first = (uint8_t *)fresh;
        refs->last = (uint8_t *)((size << 4) + fresh);
    }
}

/* makes room in a row's list of all cards and in its sorted and filtered one */
GAME_FN(0x464fc0, THISCALL, void, DeckTable_ReserveLists, (DeckTable *self, uint32_t row, uint32_t room)) {
    Reserve(&self->shown[row], room);
    Reserve(&self->all[row], room);
}
