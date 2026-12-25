#include "../cards.h"

GAME_FN(0x570f20, CDECLCALL, uint32_t, Command_SetBattleFlag, (void))
{
    GAME_VAR(uint8_t, ADDR(Battle_State)) |= 0x20;
    return END_COMMAND();
}
