#include "../decomp.h"

/* sort order by 4026c0, highest first */
GAME_FN(0x465520, CDECLCALL, int32_t, Compare_CardLevelDesc, (uint32_t *a, uint32_t *b))
{
    uint32_t x = *a;
    uint16_t y = CALL(Card_Level, *b);
    return y - (uint16_t)CALL(Card_Level, x);
}
