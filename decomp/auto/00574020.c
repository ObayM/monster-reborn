#include "../decomp.h"

/* sets or clears one of the turn's flags and ends the command */
GAME_FN(0x574020, CDECLCALL, uint32_t, Command_574020, (void))
{
    static const uint8_t bits[] = {16, 17, 19, 18, 3, 2, 4};
    uint32_t which = (GAME_VAR(uint32_t, Event_Current) & 0xfff) - 0x15;
    if (which < 7 && GAME_VAR(uint16_t, Event_Arg1)) GAME_VAR(uint32_t, Duel_Flags) |= 1u << bits[which];
    else if (which < 7) GAME_VAR(uint32_t, Duel_Flags) &= ~(1u << bits[which]);
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
