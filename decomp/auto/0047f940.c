#include "../decomp.h"

/* sets a one-time init flag, then calls the registration routine with function 0x4481f0 */
GAME_FN(0x47f940, CDECLCALL, uint32_t, sub_47f940, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl |= al;
        GAME_VAR(uint8_t, 0xa585a8) = cl;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
