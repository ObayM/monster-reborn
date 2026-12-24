#include "../decomp.h"

/* runs the two static constructors */
GAME_FN(0x5c1dea, CDECLCALL, uint32_t, InitLocks_5c1dea, (void))
{
    if (!(GAME_VAR(uint8_t, 0xa585a8) & 1)) GAME_VAR(uint8_t, 0xa585a8) |= 1;
    CALL_CDECL(0x5c1e14);
    if (!(GAME_VAR(uint8_t, 0xa585a9) & 1)) GAME_VAR(uint8_t, 0xa585a9) |= 1;
    guest_shift(4);   /* a jmp */
    return CALL_CDECL(0x5c1e20);
}
