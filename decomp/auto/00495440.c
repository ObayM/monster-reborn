#include "../decomp.h"

/* ensures the one-time init flag is set, then registers a callback */
GAME_FN(0x495440, CDECLCALL, uint32_t, Canvas_StaticInit2, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = flags | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
