#include "../decomp.h"

/* sums two calls to sub_569820 with modes 1 and 0 on the same argument */
GAME_FN(0x5699c0, CDECLCALL, int32_t, sub_5699c0, (uint32_t param_1)) {
    int32_t a = (int32_t)CALL_CDECL(0x569820, 1, param_1, 0xffffffff);
    int32_t b = (int32_t)CALL_CDECL(0x569820, 0, param_1, 0xffffffff);
    return b + a;
}
