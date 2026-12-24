#include "../decomp.h"

/* one-time init: sets a flag bit and registers a callback */
GAME_FN(0x55d860, CDECLCALL, uint32_t, RegisterInitCallback_55d860, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = cl | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0u);
}
