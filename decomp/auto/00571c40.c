#include "../decomp.h"

GAME_FN(0x571c40, CDECLCALL, uint32_t, Command_RemoveLinks, (void))
{
    uint32_t args = Event_Arg3;
    uint32_t kind = args & 0xff;
    CALL_CDECL(kind == 3 || kind - 1 > 7 ? AT_Place_RemoveMarksFrom : AT_Place_RemoveLinksFrom, GAME_VAR(uint16_t, ADDR(Event_Arg2)), Event_Arg1, args >> 8 == 0);
    return Command_State &= ~0x4000u;
}
