#include "../decomp.h"

/* sort order by 4027b0, highest first */
GAME_FN(0x465440, CDECLCALL, int32_t, Compare_CardAttackDesc, (uint32_t *a, uint32_t *b))
{
    uint32_t x = *a;
    uint16_t y = CALL(Card_Attack, *b);
    return y - (uint16_t)CALL(Card_Attack, x);
}
