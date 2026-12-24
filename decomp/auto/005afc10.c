#include "../decomp.h"

/* calls 0x40cc90 and returns whether the signed result is positive */
GAME_FN(0x5afc10, CDECLCALL, uint32_t, sub_5afc10, (uint32_t param_1)) {
    int32_t r = (int32_t)CALL_CDECL(0x40cc90, param_1);
    return (uint32_t)(0 < r);
}
