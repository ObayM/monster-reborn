#include "../decomp.h"

/* clears a 0x33c-byte block and resets bit 5 of a global flag word */
GAME_FN(0x5bdb20, CDECLCALL, void, Reset_5bdb20, (void)) {
    CALL(MemZero_5bddf0, (void *)0xa57f60, 0x33c);
    GAME_VAR(uint16_t, 0xa577fa) &= 0xffdf;
}
