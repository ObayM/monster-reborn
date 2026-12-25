#include "../types/deck_store.h"

GAME_FN(0x449e20, CDECLCALL, uint32_t, Replay_AtEnd, (void)) {
    DeckStore *store = DeckStore_Instance;
    return FIELD(uint32_t, store, 0x30) == (uint32_t)store->entries.last;
}
