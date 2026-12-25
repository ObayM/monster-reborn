#include "../decomp.h"

/* registers the do-nothing static initializer with the C library's atexit */
GAME_FN(0x5c1e14, CDECLCALL, uint32_t, Crt_RegisterStaticCallback, (void)) {
    return CALL(Exit_Register, AT_Static_DoNothing);
}
