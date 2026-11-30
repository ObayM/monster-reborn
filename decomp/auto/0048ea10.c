#include "../decomp.h"

/* registers a termination callback (atexit-style) */
GAME_FN(0x48ea10, CDECLCALL, void, sub_48ea10, (void)) {
    CALL_CDECL(0x5c387c, 0x48ea20);
}
