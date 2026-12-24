#include "../decomp.h"

/* checks whether a resource/player condition holds, returning a boolean */
GAME_FN(0x5b49a0, CDECLCALL, uint32_t, sub_5b49a0_5b49a0, (uint8_t *param)) {
    uint32_t player = 1 - (*(uint8_t *)(param + 2) & 1);
    int32_t r = (int32_t)CALL_CDECL(0x56a320, player, 1, 0, 1);
    return r > 0;
}
