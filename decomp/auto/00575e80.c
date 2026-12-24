#include "../cards.h"

/* puts a card from the hand back into a deck, if it's still there */
GAME_FN(0x575e80, CDECLCALL, uint32_t, HandToDeck_575e80, (uint8_t *card, uint32_t player, uint32_t *which))
{
    if ((int)CALL_CDECL(0x56cb40, player, which) < 0) return 0;
    uint32_t secret = OWNER(card) != 1 - player, other = -1 - player & 1, count = COUNT(other, 4) & 0xff, moved = *which;
    uint32_t place = CALL_CDECL(0x567ad0, moved & 0xfff) ? 0xc : 0xb;
    moved = *which;
    send_message(0x8e, (player & 1) | 0x1c | ((moved >> 24 & 0x7f) << 1 | (moved >> 12 & 1)) << 8, (place | (count & 0xff) << 7) << 1 | other, secret);
    if (!CALL_CDECL(0x567ad0, FIELD(uint16_t, which, 0) & 0xfff)) {
        count = COUNT(-1 - OWNER(card), 4) & 0xff;
        send_message(OWNER(card) ? 0x1f : 0x801f, CALL_CDECL(0x4022e0, FIELD(uint16_t, which, 0) & 0xfff), count, 0);
    }
    return 1;
}
