#include "../decomp.h"

/* marks a startup flag and registers the callback function */
GAME_FN(0x4182a0, CDECLCALL, uint32_t, CardView_StaticInit, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
