#include "../decomp.h"

/* sets a one-time initialization flag and registers a callback */
GAME_FN(0x5665a0, CDECLCALL, uint32_t, sub_5665a0, (void)) {
    uint8_t v = GAME_VAR(uint8_t, 0xa585a8);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = v | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
