#include "../decomp.h"

/* one-time init: sets a global flag byte bit 0, then registers a callback via 0x5c387c */
GAME_FN(0x566240, CDECLCALL, uint32_t, sub_566240, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    uint8_t al = 1;
    if ((uint8_t)(al & cl) == 0) {
        cl = (uint8_t)(cl | al);
        GAME_VAR(uint8_t, 0xa585a8) = cl;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
