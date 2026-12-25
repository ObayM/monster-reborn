#include "../decomp.h"

GAME_FN(0x571bf0, CDECLCALL, uint32_t, Command_SetLink, (void))
{
    uint32_t place = GAME_VAR(uint16_t, Event_Arg1);
    CALL(Place_SetLink, (place & 0xff) << 8 | GAME_VAR(uint16_t, Event_Current) >> 15, place >> 8, GAME_VAR(uint16_t, Event_Arg2), GAME_VAR(uint16_t, Event_Arg3));
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
