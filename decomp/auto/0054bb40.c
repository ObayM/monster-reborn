#include "../decomp.h"

/* one-time registration: sets a "done" flag bit then registers callback 0x4481f0 */
GAME_FN(0x54bb40, CDECLCALL, uint32_t, sub_54bb40, (void)) {
    if ((GAME_VAR(uint8_t, 0xa585a8) & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) |= 1;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
