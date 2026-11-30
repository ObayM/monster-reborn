#include "../decomp.h"

/* registers a termination/exit callback via the CRT (atexit-style) */
GAME_FN(0x40f2b0, CDECLCALL, uint32_t, sub_40f2b0, (void)) {
    return CALL_CDECL(0x5c387c, 0x40f2c0);
}
