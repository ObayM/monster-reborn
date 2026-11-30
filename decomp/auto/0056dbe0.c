#include "../decomp.h"

/* returns nonzero when FUN_0056db60 result is non-negative */
GAME_FN(0x56dbe0, CDECLCALL, uint32_t, sub_56dbe0_56dbe0, (uint32_t a, uint32_t b, uint32_t c)) {
    int32_t r = (int32_t)CALL_CDECL(0x56db60, a, b, c);
    return r >= 0;
}
