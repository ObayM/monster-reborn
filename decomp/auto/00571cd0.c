#include "../decomp.h"

GAME_FN(0x571cd0, CDECLCALL, uint32_t, Command_SetValue, (void))
{
    uint16_t *bonus = (uint16_t *)(Place_Value + (GAME_VAR(uint16_t, Event_Current) >> 15) * 0xd44 + GAME_VAR(uint8_t, Event_Arg1) * 0x90);
    *bonus = (GAME_VAR(uint16_t, Event_Arg3) ? *bonus : 0) + GAME_VAR(uint16_t, Event_Arg2);
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
