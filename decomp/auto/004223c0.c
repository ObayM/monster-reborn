#include "../decomp.h"

/* one-time registration of a callback */
GAME_FN(0x4223c0, CDECLCALL, uint32_t, sub_4223c0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        cl = (uint8_t)(cl | 1);
        GAME_VAR(uint8_t, 0xa585a8) = cl;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
