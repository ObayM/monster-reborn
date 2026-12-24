#include "../decomp.h"

/* calls an initializer, then tail-calls its continuation and returns its result */
GAME_FN(0x490900, CDECLCALL, uint32_t, sub_490900, (void)) {
    CALL_CDECL(0x490910);
    return CALL_CDECL(0x490920);
}
