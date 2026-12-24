#include "../decomp.h"

/* checks whether a player slot derived from arg[2]'s low bit yields a value greater than 1 */
GAME_FN(0x5b4970, CDECLCALL, uint32_t, sub_5b4970_5b4970, (const uint8_t *param)) {
    uint32_t player = 1 - (param[2] & 1);
    int32_t result = (int32_t)CALL_CDECL(0x56a320, player, 0, 0, 1);
    return (uint32_t)(result > 1);
}
