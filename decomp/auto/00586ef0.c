#include "../decomp.h"

/* ties the target to this card */
GAME_FN(0x586ef0, CDECLCALL, uint16_t, Run_HoldTarget, (uint8_t *card))
{
    uint32_t target = (uint32_t)card;
    if (card[4] & 4 || !CALL(Effect_TargetIsThere, card, 0, &target)) return 0;
    uint32_t place = FIELD(uint16_t, card, 2), player = place & 1, i = place >> 1 & 0x1f;
    if (!(GAME_VAR(uint32_t, ADDR(Place_Card) + player * 0xd44 + i * 0x90) & 0xfff)) return 0;
    if (GAME_VAR(uint32_t, ADDR(Place_Card) + (target & 1) * 0xd44 + (target >> 8 & 0xff) * 0x90) & 0xfff) CALL(Event_AddLink, player, i << 8 | player, target, 2);
    return 0;
}
