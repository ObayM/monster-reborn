#include "../decomp.h"

/* registers a callback once, guarded by a "done" flag bit */
GAME_FN(0x479fe0, CDECLCALL, uint32_t, sub_479fe0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 0x1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(cl | 0x1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
