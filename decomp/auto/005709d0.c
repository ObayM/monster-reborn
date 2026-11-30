#include "../decomp.h"

/* calls 0x56da10(a, 0xb, b) and returns whether the result is non-negative */
GAME_FN(0x5709d0, CDECLCALL, uint32_t, sub_5709d0, (uint32_t a, uint32_t b)) {
    int32_t r = (int32_t)CALL_CDECL(0x56da10, a, 0xb, b);
    return r >= 0;
}
