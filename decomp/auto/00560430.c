#include "../decomp.h"

/* one-time init: sets a "registered" flag byte, then registers the callback 0x4481f0 */
GAME_FN(0x560430, CDECLCALL, uint32_t, sub_560430, (void)) {
    uint8_t *flag = &GAME_VAR(uint8_t, 0xa585a8);
    if ((*flag & 1) == 0) {
        *flag = (uint8_t)(*flag | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
