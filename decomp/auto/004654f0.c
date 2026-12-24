#include "../decomp.h"

/* sort order by 402650 */
GAME_FN(0x4654f0, CDECLCALL, int32_t, Compare_4654f0, (uint32_t *a, uint32_t *b))
{
    uint32_t x = *a;
    uint16_t y = CALL_CDECL(0x402650, *b);
    return (uint16_t)CALL_CDECL(0x402650, x) - y;
}
