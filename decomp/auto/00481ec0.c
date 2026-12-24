#include "../decomp.h"

/* sets a one-time init flag and registers a function pointer with the game's callback installer */
GAME_FN(0x481EC0, THISCALL, uint32_t, sub_481EC0, (void *self)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa585a8);
    if ((cl & 1) == 0) {
        GAME_VAR(uint8_t, 0xa585a8) = (uint8_t)(cl | 1);
    }
    return CALL_CDECL(0x5c387c, 0x4481f0);
}
