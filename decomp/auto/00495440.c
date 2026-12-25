#include "../decomp.h"

/* the empty static-init stub of an object file: set the guard bit and register the do-nothing exit callback */
GAME_FN(0x495440, CDECLCALL, uint32_t, Canvas_StaticInit2, (void)) {
    uint8_t flags = StaticInit_Guard;
    if (!(flags & 1)) StaticInit_Guard = flags | 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
