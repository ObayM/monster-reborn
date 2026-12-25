#include "../decomp.h"

GAME_FN(0x57c680, CDECLCALL, uint32_t, Cost_TributeTwo, (uint8_t *card))
{
    CALL(Question_Tribute, card[2] & 1, 0xffff, 2);
    return 1;
}
