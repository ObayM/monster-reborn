#include "../decomp.h"

GAME_FN(0x570f20, CDECLCALL, uint32_t, Command_SetBattleFlag, (void))
{
    uint32_t state = Command_State & ~0x4000u;
    GAME_VAR(uint8_t, ADDR(Battle_State)) |= 0x20;
    return Command_State = state;
}
