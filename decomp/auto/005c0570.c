#include "../decomp.h"

/* sets a global flag if unset, then invokes a registration routine with callback 0x4481f0 */
GAME_FN(0x5c0570, CDECLCALL, uint32_t, sub_5c0570, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl = (uint8_t)(cl | al);
        GAME_VAR(uint8_t, 0xa585a8) = cl;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
