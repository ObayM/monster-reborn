#include "../decomp.h"

/* starts 41f530 and ends the command five steps later, or at once if it did nothing */
GAME_FN(0x408a40, CDECLCALL, void, Command_408a40, (void))
{
    if (!(GAME_VAR(uint32_t, Command_State) & 0x7f) && !CALL(Check_41f530, GAME_VAR(uint16_t, Event_Current) >> 15, GAME_VAR(uint16_t, Event_Arg1), GAME_VAR(uint16_t, Event_Arg2))) GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
    uint32_t state = GAME_VAR(uint32_t, Command_State);
    state = (state & ~0x7fu) | ((state + 1) & 0x7f);
    if ((state & 0x7f) >= 5) state &= ~0x4000u;
    GAME_VAR(uint32_t, Command_State) = state;
}
