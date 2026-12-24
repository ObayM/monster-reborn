#include "../decomp.h"

/* sets bit 0 of the global flag at 0xa585a8 and calls 0x5c387c with 0x4481f0 */
GAME_FN(0x54a190, THISCALL, uint32_t, sub_54a190, (void *self)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa585a8);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(flags | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
