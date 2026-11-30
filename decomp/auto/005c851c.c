#include "../decomp.h"

/* returns a pointer 0xc bytes into the object produced by 0x5c6db3 */
GAME_FN(0x5c851c, CDECLCALL, uint32_t, sub_5c851c, (void)) {
    return CALL_CDECL(0x5c6db3, 0) + 0xc;
}
