#include "../decomp.h"

/* forwards to 0x5cce13 with bit 0x80000 cleared in the second argument */
GAME_FN(0x5cce48, CDECLCALL, uint32_t, FloatControl_Set, (uint32_t param_1, uint32_t param_2)) {
    return CALL_CDECL(0x5cce13, param_1, param_2 & 0xfff7ffff);
}
