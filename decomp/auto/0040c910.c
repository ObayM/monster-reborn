#include "../decomp.h"

/* one-time init of the card picker: there is nothing to set up, but the empty cleanup is registered */
GAME_FN(0x40c910, CDECLCALL, uint32_t, Selection_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
