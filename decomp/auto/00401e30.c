#include "../decomp.h"

/* thunk: tail-calls the method at 0x540e20 with this = the global object at 0x5f2548 */
GAME_FN(0x401e30, CDECLCALL, uint32_t, sub_401e30, (void)) {
    return CALL_THIS(0x540e20, (void *)0x5f2548);
}
