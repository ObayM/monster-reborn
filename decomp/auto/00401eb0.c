#include "../decomp.h"

/* thunk: tail-calls 0x540e20 with `this` = 0x5f24e8 */
GAME_FN(0x401eb0, CDECLCALL, uint32_t, sub_401eb0, (void)) {
    return CALL_THIS(0x540e20, (void *)0x5f24e8);
}
