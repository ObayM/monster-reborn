#include "../decomp.h"

GAME_FN(0x570fb0, CDECLCALL, uint32_t, Command_ClearPlace, (void))
{
    uint32_t player = GAME_VAR(uint16_t, Event_Current) >> 15;
    GAME_VAR(uint32_t, Place_Card + player * 0xd44 + GAME_VAR(uint16_t, Event_Arg1) * 0x90) &= 0xfffff000;
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
