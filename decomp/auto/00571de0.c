#include "../decomp.h"

GAME_FN(0x571de0, CDECLCALL, uint32_t, Command_ClearLinks, (void))
{
    uint32_t player = GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15;
    GAME_VAR(uint16_t, ADDR(Place_LinkCount) + player * 0xd44 + Event_Arg1 * 0x90) = 0;
    return Command_State &= ~0x4000u;
}
