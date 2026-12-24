#include "../decomp.h"

/* marks a one-time initialization flag, then registers the callback at 0x4481f0 */
GAME_FN(0x44b8b0, CDECLCALL, uint32_t, sub_44b8b0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl |= al;
        GAME_VAR(uint8_t, 0xa585a8) = cl;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
