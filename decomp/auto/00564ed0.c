#include "../decomp.h"

/* Sets bit 0 of a global flag if clear, then registers callback 0x4481f0. */
GAME_FN(0x564ed0, CDECLCALL, uint32_t, sub_564ed0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        cl |= 1;
        GAME_VAR(uint8_t, 0xa585a8) = cl;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0u);
}
