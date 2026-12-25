#include "../decomp.h"

/* takes a card off the table and ends the command */
GAME_FN(0x570fb0, CDECLCALL, uint32_t, Command_570fb0, (void))
{
    uint32_t player = GAME_VAR(uint16_t, Event_Current) >> 15;
    GAME_VAR(uint32_t, Place_Card + player * 0xd44 + GAME_VAR(uint16_t, Event_Arg1) * 0x90) &= 0xfffff000;
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
