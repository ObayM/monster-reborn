#include "../decomp.h"

/* tests a flag byte's bit 0 via a helper and returns whether the result is nonzero */
GAME_FN(0x581770, CDECLCALL, uint32_t, sub_581770, (uint8_t *param)) {
    uint32_t r = CALL(Player_CanSpecialSummon, (uint32_t)(param[2] & 1));
    return r != 0 ? 1 : 0;
}
