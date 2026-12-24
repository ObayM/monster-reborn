#include "../decomp.h"

/* one-time initialization flag setup, then registers callback 0x4481f0 */
GAME_FN(0x54bb10, CDECLCALL, uint32_t, sub_54bb10_54bb10, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(flags | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
