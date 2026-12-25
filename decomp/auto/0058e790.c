#include "../cards.h"

GAME_FN(0x58e790, CDECLCALL, uint16_t, Run_Copycat, (uint8_t *card))
{
    uint32_t target;
    if (!CALL(Effect_TargetIsThere, card, 0, &target)) return 0;
    uint8_t *there = PLACE(target, target >> 8 & 0xff);
    if (!ID(there) || !(there[6] & 2)) return 0;
    CALL(Event_AddLink, OWNER(card), ID(there) | 0x6000, (EFFECT_AT(card) >> 1 & 0x1f) << 8 | OWNER(card), 0xb);
    return 0;
}
