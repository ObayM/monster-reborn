#include "../decomp.h"

/* 56abe0 or 56aca0 with the command's arguments */
GAME_FN(0x571c40, CDECLCALL, uint32_t, Command_571c40, (void))
{
    uint32_t args = GAME_VAR(uint16_t, 0xa550a6);
    CALL_CDECL((args & 0xff) == 3 ? 0x56aca0 : 0x56abe0, GAME_VAR(uint16_t, 0xa550a4), GAME_VAR(uint16_t, 0xa550a2), args >> 8 == 0);
    return GAME_VAR(uint32_t, 0xa558ac) &= ~0x4000u;
}
