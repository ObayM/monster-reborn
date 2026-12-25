#include "../decomp.h"

/* sort order by 402650 */
GAME_FN(0x4654f0, CDECLCALL, int32_t, Compare_CardAttribute, (uint32_t *a, uint32_t *b))
{
    uint32_t x = *a;
    uint16_t y = CALL(Card_Attribute, *b);
    return (uint16_t)CALL(Card_Attribute, x) - y;
}
