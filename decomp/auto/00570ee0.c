#include "../decomp.h"

/* moves the turn state on and ends the command */
GAME_FN(0x570ee0, CDECLCALL, uint32_t, Command_570ee0, (void))
{
    CALL_CDECL(0x5b7c50, 0);
    GAME_VAR(uint16_t, 0xa577fc) &= 0xff00;
    GAME_VAR(uint16_t, 0xa577fa) = GAME_VAR(uint8_t, 0xa577fa) | 0x900;
    return GAME_VAR(uint32_t, 0xa558ac) &= ~0x4000u;
}
