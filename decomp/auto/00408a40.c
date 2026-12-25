#include "../decomp.h"

/* starts 41f530 and ends the command five steps later, or at once if it did nothing */
GAME_FN(0x408a40, CDECLCALL, void, Command_AddChainMark, (void))
{
    if (!(Command_State & 0x7f) && !CALL(ChainMarks_AddLink, GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15, Event_Arg1, GAME_VAR(uint16_t, ADDR(Event_Arg2)))) Command_State &= ~0x4000u;
    uint32_t state = Command_State;
    state = (state & ~0x7fu) | ((state + 1) & 0x7f);
    if ((state & 0x7f) >= 5) state &= ~0x4000u;
    Command_State = state;
}
