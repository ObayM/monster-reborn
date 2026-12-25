#include "../decomp.h"

/* clears the floating point exception mask bit, then sets the control word */
GAME_FN(0x5cce48, CDECLCALL, uint32_t, FloatControl_Set, (uint32_t mode, uint32_t flags)) {
    return CALL_CDECL(0x5cce13, mode, flags & 0xfff7ffff);
}
