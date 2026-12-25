#include "../decomp.h"

/* sends messages 0x35 and 0x37 for the card */
GAME_FN(0x58cf50, CDECLCALL, uint16_t, Effect_58cf50, (uint8_t *card))
{
    if (card[4] & 4) return 0;
    CALL(Event_Post_5b9170, card[0x10] ? 0x8035 : 0x35, card[0x11], 1, 0);
    CALL(Event_Post_5b9170, (uint16_t)(FIELD(uint16_t, card, 2) << 15) | 0x37, 0, 0, 0);
    return 0;
}
