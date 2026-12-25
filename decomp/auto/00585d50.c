#include "../decomp.h"

/* 577990 on the card's target */
GAME_FN(0x585d50, CDECLCALL, uint16_t, Effect_585d50, (uint8_t *card))
{
    uint32_t place = (uint32_t)card;
    if (card[4] & 4 || !CALL(sub_583470, card, 0, &place)) return 0;
    uint32_t player = place & 0xff, i = place >> 8 & 0xff;
    if (GAME_VAR(uint16_t, Place_Card + (player & 1) * 0xd44 + i * 0x90) & 0xfff) CALL(Place_ReturnToHandBy, card, player, i);
    return 0;
}
