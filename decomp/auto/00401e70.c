#include "../decomp.h"

/* tail-thunk: runs the method at 0x540e20 with the global object at 0x5f2518 as `this` */
GAME_FN(0x401e70, CDECLCALL, uint32_t, sub_401e70, (void)) {
    return CALL_THIS(0x540e20, (void *)0x5f2518);
}
