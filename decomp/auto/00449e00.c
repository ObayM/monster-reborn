#include "../decomp.h"

GAME_FN(0x449e00, CDECLCALL, uint32_t, Replay_Advance, (void)) {
    uint32_t base = (uint32_t)DeckStore_Instance;
    FIELD(uint32_t, base, 0x30) += 0x10;
    return base;
}
