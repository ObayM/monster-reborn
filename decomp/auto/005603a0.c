#include "../decomp.h"

/* sets a one-time init flag and registers a callback */
GAME_FN(0x5603a0, CDECLCALL, uint32_t, RegisterInitCallback_5603a0, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa585a8);
    if ((flag & 1) == 0) {
        flag |= 1;
        GAME_VAR(uint8_t, 0xa585a8) = flag;
    }
    return CALL_CDECL(0x5c387c, (uint32_t)0x4481f0);
}
