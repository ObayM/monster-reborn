#include "../decomp.h"

/* 5747e0 for the card if it's still on the table */
GAME_FN(0x590640, CDECLCALL, uint16_t, Effect_590640, (uint8_t *card))
{
    uint32_t place = FIELD(uint16_t, card, 2), player = place & 1, i = place >> 1 & 0x1f;
    uint16_t id = FIELD(uint16_t, card, 0);
    if ((GAME_VAR(uint32_t, Place_Card + player * 0xd44 + i * 0x90) & 0xfff) == id) CALL(Event_Post_Flag, player, id, i << 8 | player, card[6] << 8 | 0x1c);
    return 0;
}
