#include "../decomp.h"

/* registers a function pointer (Static_DoNothing) with a subsystem callback slot */
GAME_FN(0x5c1e14, CDECLCALL, uint32_t, Crt_RegisterStaticCallback, (void)) {
    return CALL(Exit_Register, AT_Static_DoNothing);
}
