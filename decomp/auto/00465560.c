#include "../decomp.h"

/* compares the low 16 bits of the values returned by Card_SpellIcon for two pointers to card kinds */
GAME_FN(0x465560, CDECLCALL, int32_t, Compare_CardSpellIcon, (uint32_t *a, uint32_t *b))
{
    uint32_t card_a = *a;
    uint32_t card_b = *b;
    uint32_t icon_b = CALL(Card_SpellIcon, card_b);
    uint32_t icon_a = CALL(Card_SpellIcon, card_a);
    return (int32_t)((icon_a & 0xffff) - (icon_b & 0xffff));
}
