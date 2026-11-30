#include "../decomp.h"

/* registers the function at 0x4a9c30 as an atexit-style callback */
GAME_FN(0x4a9c20, CDECLCALL, void, sub_4a9c20, (void)) {
    CALL_CDECL(0x5c387c, 0x4a9c30);
}
