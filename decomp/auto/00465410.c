#include "../decomp.h"

/* sort order by 402740 */
GAME_FN(0x465410, CDECLCALL, int32_t, Compare_465410, (uint32_t *a, uint32_t *b))
{
    uint32_t x = *a;
    uint16_t y = CALL_CDECL(0x402740, *b);
    return (uint16_t)CALL_CDECL(0x402740, x) - y;
}
