#include "../decomp.h"

GAME_FN(0x571bc0, CDECLCALL, uint32_t, Command_AddLink, (void))
{
    CALL(Place_AddLink, GAME_VAR(uint16_t, Event_Arg2), GAME_VAR(uint16_t, Event_Arg1), GAME_VAR(uint16_t, Event_Arg3));
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
