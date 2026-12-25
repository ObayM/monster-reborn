#include "../types/deck_store.h"

GAME_FN(0x449e10, CDECLCALL, void, Replay_Rewind, (void)) {
    DeckStore *store = DeckStore_Instance;
    FIELD(uint32_t, store, 0x30) = (uint32_t)store->entries.first;
}
