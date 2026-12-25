#include "../decomp.h"

/* sets a one-time flag and calls game function 0x5c387c with 0x4481f0 */
GAME_FN(0x5c1aa0, CDECLCALL, uint32_t, sub_5c1aa0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(cl | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
