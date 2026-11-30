#include "../decomp.h"

/* thunk: forwards to the thiscall method at 0x540e20 with a fixed global object as `this` */
GAME_FN(0x401ef0, CDECLCALL, uint32_t, sub_401ef0, (void)) {
    return CALL_THIS(0x540e20, (void *)0x5f24b8);
}
