#include "../decomp.h"

/* Thunk for a global object's method: sets `this` to the global at 0x5f3490 and tail-calls 0x44c710. */
GAME_FN(0x494080, CDECLCALL, uint32_t, sub_494080, (void)) {
    return CALL_THIS(0x44c710, (void*)0x5f3490);
}
