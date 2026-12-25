#include "../decomp.h"

/* goes on with the battle while flag 4 is set, and says when it's over */
GAME_FN(0x5b8c00, CDECLCALL, uint32_t, Update_5b8c00, (void))
{
    if (!(GAME_VAR(uint8_t, 0xa57804) & 4)) return 0;
    CALL(DoPicked_5b8c60);
    if (GAME_VAR(uint8_t, 0xa57804) & 2) return 1;
    GAME_VAR(uint16_t, 0xa57804) &= 0xfffb;
    uint8_t state = GAME_VAR(uint8_t, 0xa57804), turn = GAME_VAR(uint8_t, 0xa577fa);
    if (!(state & 2) && (turn & 0xe) == 4 && (state & 0x78) != 0x60) CALL(Player_SetFlagBit_579930, turn & 1, 0x13, 1);
    return 1;
}
