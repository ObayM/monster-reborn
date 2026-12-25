#include "../decomp.h"

GAME_FN(0x5b8c00, CDECLCALL, uint32_t, Menu_Run, (void))
{
    if (!(GAME_VAR(uint8_t, Menu_State) & 4)) return 0;
    CALL(Menu_DoPicked);
    if (GAME_VAR(uint8_t, Menu_State) & 2) return 1;
    GAME_VAR(uint16_t, Menu_State) &= 0xfffb;
    uint8_t state = GAME_VAR(uint8_t, Menu_State), turn = GAME_VAR(uint8_t, Duel_Phase);
    if (!(state & 2) && (turn & 0xe) == 4 && (state & 0x78) != 0x60) CALL(Player_ChangeFlag, turn & 1, 0x13, 1);
    return 1;
}
