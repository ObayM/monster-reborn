#include "../decomp.h"

/* Sets a one-time init flag and registers a callback via a cdecl call. */
GAME_FN(0x54ad00, CDECLCALL, uint32_t, sub_54ad00, (void)) {
    uint8_t v = GAME_VAR(uint8_t, 0xa585a8);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(v | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
