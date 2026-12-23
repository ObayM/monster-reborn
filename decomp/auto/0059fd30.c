#include "../decomp.h"

/* clears a bit and notifies a handler with two bytes of state */
GAME_FN(0x59fd30, THISCALL, void, sub_59fd30, (void *self)) {
    uint32_t hi = ((uint32_t)GAME_VAR(uint16_t, 0xa5780a) >> 8) & 1;
    uint32_t lo = GAME_VAR(uint32_t, 0xa5780c) & 0xff;
    CALL_CDECL(0x5ad960, hi, lo);
    GAME_VAR(uint16_t, 0xa57804) &= 0xfffd;
}
