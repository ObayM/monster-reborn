#include "../decomp.h"

GAME_FN(0x449e10, CDECLCALL, void, Replay_Rewind, (void)) {
    uint8_t *p = (uint8_t *)(uint32_t)DeckStore_Instance;
    FIELD(uint32_t, p, 0x30) = FIELD(uint32_t, p, 0x08);
}
