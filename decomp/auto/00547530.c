#include "../decomp.h"

/* one-time callback registration: sets init flag bit 0 and registers function pointer 0x4481f0 */
GAME_FN(0x547530, CDECLCALL, uint32_t, sub_547530, (void)) {
    uint8_t b = GAME_VAR(uint8_t, 0xa585a8);
    if ((b & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(b | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
