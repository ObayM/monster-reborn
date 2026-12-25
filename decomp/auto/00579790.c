#include "../decomp.h"

/* forwards three arguments to Event_Post_Flag, injecting a 16-bit flag word built from the first */
GAME_FN(0x579790, CDECLCALL, uint32_t, Dispatch_579790, (uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t flags = (a & 0xff) | 0xb00;
    return CALL(Event_Post_Flag, a, b, flags, c);
}
