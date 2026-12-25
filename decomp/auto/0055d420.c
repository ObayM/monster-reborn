#include "../decomp.h"

/* marks a one-time init flag and registers a callback */
GAME_FN(0x55d420, CDECLCALL, uint32_t, Transition_StaticInit1, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
