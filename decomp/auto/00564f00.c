#include "../decomp.h"

/* marks a one-time init flag and registers a callback */
GAME_FN(0x564f00, CDECLCALL, uint32_t, Init_RegisterCallback_564f00, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    uint8_t al = 1;
    if ((cl & al) == 0) {
        cl |= al;
        GAME_VAR(uint8_t, 0xa585a8) = cl;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
