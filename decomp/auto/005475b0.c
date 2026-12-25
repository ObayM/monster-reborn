#include "../decomp.h"

/* one-time setup: sets a flag and registers the callback at 0x4481f0 */
GAME_FN(0x5475b0, CDECLCALL, uint32_t, sub_5475b0, (void)) {
    uint8_t cl = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(cl | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
