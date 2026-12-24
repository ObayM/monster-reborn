#include "../decomp.h"

/* clears the state at a53cc0 and puts its defaults back */
GAME_FN(0x5be160, CDECLCALL, uint32_t, Reset_5be160, (void))
{
    CALL_CDECL(0x5bddf0, 0xa53cc0, 0x1188);
    GAME_VAR(uint16_t, 0xa53cc8) = 0x10;
    GAME_VAR(uint16_t, 0xa53cc6) = 0xff;
    guest_shift(4);   /* a jmp */
    return CALL_CDECL(0x5be0a0);
}
