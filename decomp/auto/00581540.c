#include "../cards.h"

/* can this card answer the opponent's trap: one of the cards in 567c90's list, with something on the table it may be aimed at */
GAME_FN(0x581540, CDECLCALL, uint32_t, Check_581540, (uint8_t *card, uint8_t *other, uint32_t c))
{
    if (c || !other || (EFFECT_AT(other) & 0x3e) < 10 || (EFFECT_AT(other) & 0x3000) == 0x2000 || !CALL(Effect_TargetsMonster, other)) return 0;
    if ((EFFECT_AT(other) >> 14 & 1 ^ OWNER(other)) != 1 - OWNER(card) || TYPE(EFFECT_ID(other)) != 0x16) return 0;
    for (uint32_t player = 0; player < 2; player++)
        for (uint32_t i = 0; i < 5; i++) if (CALL(Place_CanBeTargeted, player, i) && CALL(Check_582520, other, player, i)) return 1;
    return 0;
}
