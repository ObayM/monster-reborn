#include "../decomp.h"

/* sets a one-time initialization flag and registers a function pointer */
GAME_FN(0x567470, CDECLCALL, uint32_t, sub_567470, (void)) {
    if ((GAME_VAR(uint8_t, 0xa585a8) & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) |= 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
