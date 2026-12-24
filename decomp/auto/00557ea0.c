#include "../decomp.h"

/* wrapper that forwards ten arguments to sub_558880 with two arguments reordered and two constants inserted */
GAME_FN(0x557ea0, CDECLCALL, uint32_t, sub_557ea0,
        (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5,
         uint32_t arg6, uint32_t arg7, uint32_t arg8, uint32_t arg9, uint32_t arg10)) {
    return CALL_CDECL(0x558880, arg2, arg1, arg3, arg4, arg5, 0, arg6, arg7, 8, arg8);
}
