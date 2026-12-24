#include "../decomp.h"

/* sets a one-time init flag and registers an init callback */
GAME_FN(0x544560, CDECLCALL, uint32_t, sub_544560, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        cl |= 1;
        GAME_VAR(uint8_t, 0xa585a8) = cl;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0u);
}
