#include "../decomp.h"

/* sort order by 402740 */
GAME_FN(0x465410, CDECLCALL, int32_t, Compare_CardFrame, (uint32_t *a, uint32_t *b))
{
    uint32_t x = *a;
    uint16_t y = CALL(Card_Frame, *b);
    return (uint16_t)CALL(Card_Frame, x) - y;
}
