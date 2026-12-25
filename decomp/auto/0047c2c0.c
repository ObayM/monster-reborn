#include "../decomp.h"

/* static-init guard: marks flag byte StaticInit_Guard as initialized, then registers callback 0x4481f0 */
GAME_FN(0x47c2c0, CDECLCALL, uint32_t, sub_47c2c0, (void)) {
    uint8_t v = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(v | 1);
    }
    return CALL(sub_5c387c, 0x4481f0u);
}
