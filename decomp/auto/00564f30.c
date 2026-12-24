#include "../decomp.h"

/* sets a one-time init flag and registers a callback with the subsystem at 0x5c387c */
GAME_FN(0x564f30, CDECLCALL, uint32_t, SetInitFlag_564f30, (void)) {
    uint8_t v = GAME_VAR(uint8_t, 0xa585a8);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(v | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
