#include "../decomp.h"

/* sets a one-time init flag at 0xa585a8 and registers callback 0x4481f0 */
GAME_FN(0x43c520, CDECLCALL, uint32_t, sub_43c520, (void)) {
    uint8_t v = GAME_VAR(uint8_t, 0xa585a8);
    if ((v & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(v | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
