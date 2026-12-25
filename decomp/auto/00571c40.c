#include "../decomp.h"

/* 56aca0 for command kinds 0, 3 and above 8, else 56abe0, with the command's arguments */
GAME_FN(0x571c40, CDECLCALL, uint32_t, Command_571c40, (void))
{
    uint32_t args = GAME_VAR(uint16_t, Event_Arg3);
    uint32_t kind = args & 0xff;
    CALL_CDECL(kind == 3 || kind - 1 > 7 ? 0x56aca0 : 0x56abe0, GAME_VAR(uint16_t, Event_Arg2), GAME_VAR(uint16_t, Event_Arg1), args >> 8 == 0);
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
