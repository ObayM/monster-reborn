#include "../decomp.h"

/* calls an initializer, then passes its result to another routine */
GAME_FN(0x5a0140, CDECLCALL, uint32_t, sub_5a0140, (void)) {
    uint32_t u = CALL_CDECL(0x5beeb0);
    return CALL_CDECL(0x5a0150, u);
}
