#include "../decomp.h"

/* sets bit 0 of a global init flag if clear, then registers a callback with the game */
GAME_FN(0x4936f0, CDECLCALL, uint32_t, RegisterCallback_4936f0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = cl | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
