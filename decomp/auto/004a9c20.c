#include "../decomp.h"

/* registers the function at 0x4a9c30 as an atexit-style callback */
GAME_FN(0x4a9c20, CDECLCALL, uint32_t, sub_4a9c20, (void)) {
    return CALL_CDECL(0x5c387c, 0x4a9c30);
}
