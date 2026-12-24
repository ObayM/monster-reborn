#include "../decomp.h"

/* lazily initializes a global flag and registers a callback with the subsystem at 0x5c387c */
GAME_FN(0x494850, CDECLCALL, uint32_t, RegisterCallback_494850, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        cl |= 1;
        GAME_VAR(uint8_t, 0xa585a8) = cl;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
