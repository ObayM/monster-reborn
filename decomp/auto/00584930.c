#include "../decomp.h"

/* turns the target to attack position with 5751e0 */
GAME_FN(0x584930, CDECLCALL, uint16_t, Effect_584930, (uint8_t *card))
{
    uint32_t place = (uint32_t)card;
    if (card[4] & 4 || !CALL(sub_583470, card, 0, &place)) return 0;
    uint32_t player = place & 0xff, i = place >> 8 & 0xff;
    if (!CALL(sub_583510, card, player, i)) return 0;
    uint32_t flags = GAME_VAR(uint16_t, Place_Flags + (player & 1) * 0xd44 + i * 0x90);
    if (flags & 1) CALL(Effect_SwitchPosition, card, player, i, !(flags & 2), 1);
    return 0;
}
