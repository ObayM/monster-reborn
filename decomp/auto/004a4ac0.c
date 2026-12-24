#include "../decomp.h"

/* sets a "registered" flag byte and registers a callback via sub_5c387c */
GAME_FN(0x4a4ac0, CDECLCALL, uint32_t, sub_4a4ac0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = cl | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
