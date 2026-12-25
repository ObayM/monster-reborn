#include "../decomp.h"

GAME_FN(0x581770, CDECLCALL, uint32_t, CanUse_SummonFromDeck, (uint8_t *param)) {
    uint32_t r = CALL(Player_CanSpecialSummon, (uint32_t)(param[2] & 1));
    return r != 0 ? 1 : 0;
}
