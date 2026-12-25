#include "../decomp.h"

/* one-time callback registration: sets init flag bit 0 and registers function pointer 0x4481f0 */
GAME_FN(0x547530, CDECLCALL, uint32_t, sub_547530, (void)) {
    uint8_t b = GAME_VAR(uint8_t, StaticInit_Guard);
    if ((b & 1) == 0) {
        GAME_VAR(uint8_t, StaticInit_Guard) = (uint8_t)(b | 1);
    }
    return CALL(sub_5c387c, 0x4481f0);
}
