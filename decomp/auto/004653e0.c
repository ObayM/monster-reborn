#include "../decomp.h"

/* sort order by 402540 */
GAME_FN(0x4653e0, CDECLCALL, int32_t, Compare_CardNumber, (uint32_t *a, uint32_t *b))
{
    uint32_t x = *a;
    uint16_t y = CALL(Card_SortRank, *b);
    return (uint16_t)CALL(Card_SortRank, x) - y;
}
