#include "../decomp.h"

/* sort order by 4026c0, highest first */
GAME_FN(0x465520, CDECLCALL, int32_t, Compare_465520, (uint32_t *a, uint32_t *b))
{
    uint32_t x = *a;
    uint16_t y = CALL_CDECL(0x4026c0, *b);
    return y - (uint16_t)CALL_CDECL(0x4026c0, x);
}
