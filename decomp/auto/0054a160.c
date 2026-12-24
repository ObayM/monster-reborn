#include "../decomp.h"

/* sets a one-time init flag and registers a function with the caller at 0x5c387c */
GAME_FN(0x54a160, CDECLCALL, uint32_t, sub_54a160, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa585a8);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = flag | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
