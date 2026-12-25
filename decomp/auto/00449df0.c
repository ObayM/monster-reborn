#include "../decomp.h"

GAME_FN(0x449df0, CDECLCALL, uint32_t, Replay_GetEvent, (void)) {
    uint32_t p = GAME_VAR(uint32_t, 0x5f3248);
    uint32_t q = FIELD(uint32_t, p, 0x30);
    return FIELD(uint32_t, q, 0x04);
}
