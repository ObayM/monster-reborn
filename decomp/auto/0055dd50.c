#include "../decomp.h"

/* one-time registration: marks the guard flag and registers a callback */
GAME_FN(0x55dd50, CDECLCALL, uint32_t, Mutex_StaticInit3, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
