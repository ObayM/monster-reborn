#include "../decomp.h"

/* forwards three arguments to 0x5747e0, injecting a 16-bit flag word built from the first */
GAME_FN(0x579790, CDECLCALL, uint32_t, Dispatch_579790, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t flags = (a & 0xff) | 0xb00;
    return CALL_CDECL(0x5747e0, a, b, flags, c);
}
