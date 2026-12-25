#include "../decomp.h"

/* 56b1c0 with the command's arguments */
GAME_FN(0x571bf0, CDECLCALL, uint32_t, Command_571bf0, (void))
{
    uint32_t place = GAME_VAR(uint16_t, Event_Arg1);
    CALL(sub_56b1c0, (place & 0xff) << 8 | GAME_VAR(uint16_t, Event_Current) >> 15, place >> 8, GAME_VAR(uint16_t, Event_Arg2), GAME_VAR(uint16_t, Event_Arg3));
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
