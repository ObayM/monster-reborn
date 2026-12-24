#include "../decomp.h"

/* tail-call thunk: invokes thiscall routine 0x402440 on global object 0x5f2480 */
GAME_FN(0x402640, CDECLCALL, uint32_t, sub_402640, (void)) {
    return CALL_THIS(0x402440, (uint32_t)0x5f2480);
}
