#include "../decomp.h"

GAME_FN(0x590640, CDECLCALL, uint16_t, Run_Bazoo, (uint8_t *card))
{
    uint32_t place = FIELD(uint16_t, card, 2), player = place & 1, i = place >> 1 & 0x1f;
    uint16_t id = FIELD(uint16_t, card, 0);
    if ((GAME_VAR(uint32_t, ADDR(Place_Card) + player * 0xd44 + i * 0x90) & 0xfff) == id) CALL(Event_AddLink, player, id, i << 8 | player, card[6] << 8 | 0x1c);
    return 0;
}
