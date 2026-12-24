#include "../decomp.h"

/* thunk: invokes function 0x540e80 (thiscall) on the global object at 0x5f24b8 */
GAME_FN(0x401f10, CDECLCALL, uint32_t, sub_401f10, (void)) {
    return CALL_THIS(0x540e80, (void *)0x5f24b8);
}
