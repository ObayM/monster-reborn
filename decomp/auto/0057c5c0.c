#include "../decomp.h"

GAME_FN(0x57c5c0, CDECLCALL, uint32_t, Cost_PayLife, (uint8_t *card))
{
    uint32_t r = CALL(Card_LifeCost, card[2] & 1, FIELD(uint16_t, card, 0));
    CALL(Player_PayLife, card[2] & 1, r);
    return 1;
}
