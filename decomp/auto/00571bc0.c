#include "../decomp.h"

/* 56ab60 with the command's three arguments */
GAME_FN(0x571bc0, CDECLCALL, uint32_t, Command_571bc0, (void))
{
    CALL(sub_56ab60, GAME_VAR(uint16_t, 0xa550a4), GAME_VAR(uint16_t, 0xa550a2), GAME_VAR(uint16_t, 0xa550a6));
    return GAME_VAR(uint32_t, Command_State) &= ~0x4000u;
}
