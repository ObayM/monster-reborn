#include "../types/deck_store.h"

/* Appends a heap copy of an 8-byte replay event to the deck store's replay list. */
GAME_FN(0x449d50, CDECLCALL, void, Replay_AddEvent, (uint32_t *event)) {
    SharedRef ref;
    uint32_t *copy = (uint32_t *)CALL(Mem_Alloc, 8);

    if (copy) {
        copy[0] = event[0];
        copy[1] = event[1];
    }

    ref.vtbl = ADDR(ReplayEventRef_Vtable);
    ref.obj = copy;
    ref.next = &ref;
    ref.prev = &ref;

    DeckStore *store = DeckStore_Instance;
    CALL(Vector_InsertReplayEvents, &store->entries, store->entries.last, 1, &ref);

    ref.vtbl = ADDR(ReplayEventRef_Vtable);
    if (ref.next) {
        if (ref.next != &ref) {
            ref.next->prev = ref.prev;
            ref.prev->next = ref.next;
        } else if (ref.obj) {
            CALL(Mem_Free, ref.obj);
        }
    }
}
