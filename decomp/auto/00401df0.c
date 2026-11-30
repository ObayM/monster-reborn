#include "../decomp.h"

/* tail-call thunk: forwards to a thiscall method on the global object at 0x5f2578 */
GAME_FN(0x401df0, CDECLCALL, uint32_t, sub_401df0, (void)) {
    return CALL_THIS(0x540e20, (void *)0x5f2578);
}
