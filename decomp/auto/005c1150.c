#include "../decomp.h"

/* sets bit 0 of global 0xa585a8 if clear, then calls 0x5c387c with 0x4481f0 */
GAME_FN(0x5c1150, CDECLCALL, uint32_t, sub_5c1150, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(cl | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
