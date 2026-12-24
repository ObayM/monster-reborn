#include "../decomp.h"

/* one-time init guard: sets bit 0 of a flag, then registers a callback with 0x5c387c */
GAME_FN(0x5448e0, CDECLCALL, uint32_t, Init_RegisterCallback_5448e0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = cl | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
