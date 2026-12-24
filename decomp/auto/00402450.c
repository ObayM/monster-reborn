#include "../decomp.h"

/* thunk: calls thiscall method at 0x402440 with fixed object at 0x5f2448 */
GAME_FN(0x402450, CDECLCALL, uint32_t, sub_402450, (void)) {
    return CALL_THIS(0x402440, (void *)0x5f2448);
}
