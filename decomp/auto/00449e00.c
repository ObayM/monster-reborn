#include "../types/deck_store.h"

GAME_FN(0x449e00, CDECLCALL, uint32_t, Replay_Advance, (void)) {
    DeckStore *store = DeckStore_Instance;
    FIELD(uint32_t, store, 0x30) += 0x10;
    return (uint32_t)store;
}
