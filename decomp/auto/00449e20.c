#include "../decomp.h"

GAME_FN(0x449e20, CDECLCALL, uint32_t, Replay_AtEnd, (void)) {
    uint32_t base = GAME_VAR(uint32_t, 0x5f3248);
    return FIELD(uint32_t, base, 0x30) == FIELD(uint32_t, base, 0x0c);
}
