#include "../decomp.h"

/* thunk: calls void method at Object_SetVtbl_40f280 on global object 0x5f25e8, preserving caller's edx */
GAME_FN(0x40f2c0, FASTCALL, uint32_t, sub_40f2c0, (uint32_t ecx_arg, uint32_t edx_arg)) {
    (void)ecx_arg;
    return CALL_FAST(AT_Object_SetVtbl_40f280, (uint32_t)0x5f25e8, edx_arg);
}
