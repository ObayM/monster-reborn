#include "../decomp.h"

GAME_FN(0x571bc0, CDECLCALL, uint32_t, Command_AddLink, (void))
{
    CALL(Place_AddLink, GAME_VAR(uint16_t, 0xa550a4), GAME_VAR(uint16_t, 0xa550a2), GAME_VAR(uint16_t, 0xa550a6));
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
