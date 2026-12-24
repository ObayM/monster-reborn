#include "../decomp.h"

/* sets a one-time init flag, then registers a function with the engine */
GAME_FN(0x54d3c0, CDECLCALL, uint32_t, sub_54d3c0, (void)) {
    uint8_t v = GAME_VAR(uint8_t, 0xa585a8);
    if ((v & 1) == 0) {
        v |= 1;
        GAME_VAR(uint8_t, 0xa585a8) = v;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0u);
}
