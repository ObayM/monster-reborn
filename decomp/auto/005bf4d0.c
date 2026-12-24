#include "../decomp.h"

/* sets a one-shot flag byte, then registers 0x4481f0 via sub_5c387c */
GAME_FN(0x5bf4d0, CDECLCALL, uint32_t, sub_5bf4d0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((1 & cl) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = cl | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
