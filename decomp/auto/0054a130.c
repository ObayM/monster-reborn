#include "../decomp.h"

/* one-time init: sets bit 0 of a flag byte and registers callback 0x4481f0 */
GAME_FN(0x54a130, THISCALL, uint32_t, sub_54a130, (uint32_t self)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        cl |= 1;
        GAME_VAR(uint8_t, 0xa585a8) = cl;
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
