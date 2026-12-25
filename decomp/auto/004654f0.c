#include "../decomp.h"

/* sort order of two cards by their attribute */
GAME_FN(0x4654f0, CDECLCALL, int32_t, Compare_CardAttribute, (uint32_t *a, uint32_t *b))
{
    uint32_t card_a = *a;
    uint16_t attribute_b = (uint16_t)CALL(Card_Attribute, *b);
    return (int32_t)(uint16_t)CALL(Card_Attribute, card_a) - attribute_b;
}
