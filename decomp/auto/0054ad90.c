#include "../decomp.h"

/* sets an init flag then calls sub_5c387c with a fixed callback */
GAME_FN(0x54ad90, CDECLCALL, uint32_t, sub_54ad90, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    uint8_t al = 1;
    if ((al & cl) == 0) {
        cl |= al;
        GAME_VAR(uint8_t, 0xa585a8) = cl;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
