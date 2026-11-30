#include "../decomp.h"

/* clears flag byte at this+9; if this is the active global object, also runs its teardown at 0x494700 */
GAME_FN(0x493e30, THISCALL, void, sub_493e30, (uint8_t *self)) {
    if (self == (uint8_t *)GAME_VAR(uint32_t, 0x5f3474)) {
        CALL_CDECL(0x494700);
    }
    self[9] = 0;
}
