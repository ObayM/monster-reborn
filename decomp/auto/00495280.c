#include "../decomp.h"

/* registers callback Static_DoNothing once */
GAME_FN(0x495280, CDECLCALL, uint32_t, Canvas_StaticInit1, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
