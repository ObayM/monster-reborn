#include "../decomp.h"

/* returns 1 if the 12-bit field at the indexed global entry is zero */
GAME_FN(0x5b5010, CDECLCALL, uint32_t, sub_5b5010, (const uint8_t *param))
{
    uint32_t index = (((uint32_t)param[2]) & 1u) * 849u;
    uint32_t value = (&GAME_VAR(uint32_t, 0xa56314))[index];
    return (value & 0xfffu) == 0u;
}
