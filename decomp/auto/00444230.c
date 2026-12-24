#include "../decomp.h"

/* thunk: forwards to 0x4438d0 with `this` set to the global at 0x5f3234 */
GAME_FN(0x444230, CDECLCALL, uint32_t, sub_444230, (void)) {
    return CALL_THIS(0x4438d0, GAME_VAR(uint32_t, 0x5f3234));
}
