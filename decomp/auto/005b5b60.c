#include "../decomp.h"

/* queries a flag byte's bit 0 through 0x5afe90 and returns whether the result is <= 0 */
GAME_FN(0x5b5b60, CDECLCALL, uint32_t, sub_5b5b60_5b5b60, (uint8_t *param))
{
    uint32_t r = CALL_CDECL(0x5afe90, (uint32_t)(param[2] & 1));
    return ((int32_t)r <= 0) ? 1 : 0;
}
