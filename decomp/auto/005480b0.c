#include "../decomp.h"

/* forwards an address to a registration routine (e.g. atexit-style) */
GAME_FN(0x5480b0, CDECLCALL, uint32_t, sub_5480b0, (void)) {
    return CALL(sub_5c387c, AT_Cleanup_5480c0);
}
