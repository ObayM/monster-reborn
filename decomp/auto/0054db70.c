#include "../decomp.h"

/* sets a one-time init flag and registers a callback */
GAME_FN(0x54db70, CDECLCALL, uint32_t, sub_54db70, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = cl | 1;
    }
    return CALL_CDECL(0x5c387c, (uint32_t)0x4481f0);
}
