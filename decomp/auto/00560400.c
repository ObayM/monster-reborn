#include "../decomp.h"

/* one-time init flag guarded by bit 0, then registers callback 0x4481f0 */
GAME_FN(0x560400, CDECLCALL, uint32_t, sub_560400, (void)) {
    uint8_t flag = GAME_VAR(uint8_t, 0xa585a8);
    if ((flag & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = flag | 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
