#include "../decomp.h"

/* compares two cards by their level, highest first */
GAME_FN(0x465520, CDECLCALL, int32_t, Compare_CardLevelDesc, (uint32_t *a, uint32_t *b))
{
    uint32_t kind_a = *a;
    uint16_t level_b = CALL(Card_Level, *b);
    return level_b - (uint16_t)CALL(Card_Level, kind_a);
}
