#include "../decomp.h"

/* sets a one-time init flag, then registers a callback with the runtime */
GAME_FN(0x4a4fe0, CDECLCALL, uint32_t, sub_4a4fe0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(cl | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
