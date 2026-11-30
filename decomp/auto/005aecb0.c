#include "../decomp.h"

/* dispatches to one of two helpers based on the 4th argument; both get the first three args */
GAME_FN(0x5aecb0, CDECLCALL, uint32_t, sub_5aecb0_5aecb0, (uint32_t a, uint32_t b, uint32_t c, int32_t d)) {
    if (d != 0) {
        return CALL_CDECL(0x56a0d0, a, b, c);
    }
    return CALL_CDECL(0x56a140, a, b, c);
}
