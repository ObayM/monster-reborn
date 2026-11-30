#include "../decomp.h"

/* calls 0x59ff90 with three args and returns 8 if the result is nonzero, else 0 */
GAME_FN(0x5a0070, CDECLCALL, uint32_t, sub_5a0070_5a0070, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t r = CALL_CDECL(0x59ff90, a, b, c);
    return r != 0 ? 8 : 0;
}
