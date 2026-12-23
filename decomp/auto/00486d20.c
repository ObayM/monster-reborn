#include "../decomp.h"

/* tail-calls the method at 0x487e20 with `this` taken from a global singleton */
GAME_FN(0x486d20, CDECLCALL, uint32_t, sub_486d20, (void)) {
    return CALL_THIS(0x487e20, GAME_VAR(uint32_t, 0x5f3404));
}
