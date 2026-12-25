#include "../decomp.h"

/* registers a termination/exit callback via the CRT (atexit-style) */
GAME_FN(0x40f2b0, CDECLCALL, uint32_t, Rand_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_Rand_DestructGlobal);
}
