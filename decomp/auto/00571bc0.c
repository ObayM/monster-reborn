#include "../decomp.h"

GAME_FN(0x571bc0, CDECLCALL, uint32_t, Command_AddLink, (void))
{
    CALL(Place_AddLink, GAME_VAR(uint16_t, ADDR(Event_Arg2)), Event_Arg1, Event_Arg3);
    return Command_State &= ~0x4000u;
}
