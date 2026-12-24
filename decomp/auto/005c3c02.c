#include "../decomp.h"

/* the C library's rand */
GAME_FN(0x5c3c02, CDECLCALL, int, rand_5c3c02, (void)) {
    uint32_t thread = CALL_CDECL(0x5c6db3);
    FIELD(uint32_t, thread, 0x14) = FIELD(uint32_t, thread, 0x14) * 214013 + 2531011;
    return FIELD(uint32_t, thread, 0x14) >> 16 & 0x7fff;
}
