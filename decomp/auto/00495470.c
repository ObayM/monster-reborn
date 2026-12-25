#include "../decomp.h"

/* registers a callback once via a one-shot init flag */
GAME_FN(0x495470, CDECLCALL, uint32_t, Canvas_StaticInit3, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        StaticInit_Guard = (uint8_t)(flags | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
