#include "../decomp.h"

/* one-time init: sets bit 1 of a state byte and, if enabled, runs an init routine with a stored handle */
GAME_FN(0x558b90, THISCALL, void, Init_Once_558b90, (void *self)) {
    uint8_t cl = GAME_VAR(uint8_t, 0xa52eb8);
    if ((cl & 2) != 0)
        return;
    cl |= 2;
    GAME_VAR(uint8_t, 0xa52eb8) = cl;
    if (GAME_VAR(uint8_t, 0xa52eb0) != 0) {
        CALL_CDECL(0x54a2d0, GAME_VAR(uint32_t, 0xa52eb4));
    }
}
