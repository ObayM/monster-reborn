#include "../decomp.h"

/* registers a termination callback (atexit-style) */
GAME_FN(0x48ea10, CDECLCALL, uint32_t, sub_48ea10, (void)) {
    return CALL(sub_5c387c, AT_InitOnce_48ea20);
}
