#include "../decomp.h"

/* forwards to the function at 0x496610 with a global object as its 'this' pointer */
GAME_FN(0x494220, CDECLCALL, uint32_t, sub_494220, (void)) {
    return CALL_THIS(0x496610, (void *)0x5f34a8);
}
