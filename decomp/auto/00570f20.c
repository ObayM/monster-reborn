#include "../decomp.h"

/* sets flag 0x20 at a57840 and ends the command */
GAME_FN(0x570f20, CDECLCALL, uint32_t, Command_570f20, (void))
{
    uint32_t state = GAME_VAR(uint32_t, 0xa558ac) & ~0x4000u;
    GAME_VAR(uint8_t, 0xa57840) |= 0x20;
    return GAME_VAR(uint32_t, 0xa558ac) = state;
}
