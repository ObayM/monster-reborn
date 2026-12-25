#include "../decomp.h"

GAME_FN(0x5897b0, CDECLCALL, uint16_t, Run_Waboku, (uint8_t *card))
{
    if (!(card[4] & 4)) CALL(Player_ChangeFlag, card[2] & 1, 0x16, 1);
    return 0;
}
