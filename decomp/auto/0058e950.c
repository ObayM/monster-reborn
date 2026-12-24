#include "../cards.h"

/* takes control of the opponent's chosen monster of kind 7, until the end of this turn or the next */
GAME_FN(0x58e950, CDECLCALL, uint16_t, Effect_58e950, (uint8_t *card))
{
    uint32_t place;
    if (card[4] & 4 || !CALL_CDECL(0x583470, card, 0, &place)) return 0;
    uint32_t player = place & 0xff, i = place >> 8 & 0xff;
    if (player == OWNER(card) || !ID(PLACE(player, i)) || !(PLACE(player, i)[6] & 2) || (uint16_t)CALL_CDECL(0x56f6d0, player, i) != 7) return 0;
    uint32_t turns = (OWNER(card) == TURN_OF ? 2 : 1);
    CALL_CDECL(0x5747e0, player, EFFECT_ID(card), i << 8 | player, OWNER(card) << 8 | turns << 4 | 3);
    return 0;
}
