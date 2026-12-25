#include "../decomp.h"

/* static initializer: registers Static_DoNothing as an atexit/onexit callback */
GAME_FN(0x4867e0, CDECLCALL, uint32_t, Atexit_RegisterNothing, (void)) {
    return CALL(Exit_Register, AT_Static_DoNothing);
}
