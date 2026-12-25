#include "../decomp.h"

GAME_FN(0x57cb50, CDECLCALL, uint32_t, Cost_TributeItself, (uint8_t *card))
{
    uint32_t place = FIELD(uint16_t, card, 2);
    CALL(Place_Tribute, place & 1, place >> 1 & 0x1f);
    return 1;
}
