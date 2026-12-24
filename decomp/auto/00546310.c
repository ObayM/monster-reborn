#include "../decomp.h"

/* thunk: tail-calls a thiscall method on the global object at 0x5f6df8 */
GAME_FN(0x546310, CDECLCALL, uint32_t, sub_546310, (void)) {
    return CALL_THIS(0x546cb0, (void *)0x5f6df8);
}
