#include "../decomp.h"

/* sets a one-shot init flag, then registers callback 0x4481f0 */
GAME_FN(0x4a6320, CDECLCALL, uint32_t, sub_4a6320, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = cl | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0u);
}
