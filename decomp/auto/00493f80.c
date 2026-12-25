#include "../decomp.h"

/* one-time init: sets a "registered" flag byte, then registers callback 0x4481f0 */
GAME_FN(0x493f80, CDECLCALL, uint32_t, sub_493f80, (void)) {
    uint8_t v = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((v & 1) == 0) {
        v |= 1;
        GAME_VAR(uint8_t, StaticInit_Guard) = v;
    }
    return CALL(sub_5c387c, 0x4481f0);
}
