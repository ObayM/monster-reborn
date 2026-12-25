#include "../decomp.h"

GAME_FN(0x570f20, CDECLCALL, uint32_t, Command_SetBattleFlag, (void))
{
    uint32_t state = GAME_VAR(uint32_t, Command_State) & ~0x4000u;
    GAME_VAR(uint8_t, Battle_State) |= 0x20;
    return GAME_VAR(uint32_t, Command_State) = state;
}
