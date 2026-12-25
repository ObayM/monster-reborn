#include "../decomp.h"

/* clears the field at 0xa of a card on the table and ends the command */
GAME_FN(0x571de0, CDECLCALL, uint32_t, Command_571de0, (void))
{
    uint32_t player = GAME_VAR(uint16_t, Event_Current) >> 15;
    GAME_VAR(uint16_t, Place_LinkCount + player * 0xd44 + GAME_VAR(uint16_t, Event_Arg1) * 0x90) = 0;
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
