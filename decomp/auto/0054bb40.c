#include "../decomp.h"

/* one-time registration: sets a "done" flag bit then registers callback Static_DoNothing */
GAME_FN(0x54bb40, CDECLCALL, uint32_t, MovieRef_StaticInit3, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
