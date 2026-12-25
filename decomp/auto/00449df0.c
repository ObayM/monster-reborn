#include "../decomp.h"

GAME_FN(0x449df0, CDECLCALL, uint32_t, Replay_GetEvent, (void)) {
    uint32_t p = (uint32_t)DeckStore_Instance;
    uint32_t q = FIELD(uint32_t, p, 0x30);
    return FIELD(uint32_t, q, 0x04);
}
