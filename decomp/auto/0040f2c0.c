#include "../decomp.h"

/* thunk: calls void method at Rand_DestructBase on global object Rand_Twister, preserving caller's edx */
GAME_FN(0x40f2c0, FASTCALL, uint32_t, Rand_DestructGlobal, (uint32_t ecx_arg, uint32_t edx_arg)) {
    (void)ecx_arg;
    return CALL_FAST(AT_Rand_DestructBase, ADDR(Rand_Twister), edx_arg);
}
