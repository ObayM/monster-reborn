#include "../decomp.h"

/* registers the do-nothing exit callback once, guarded by a "done" flag bit */
GAME_FN(0x479fe0, CDECLCALL, uint32_t, TextKeys_StaticInit, (void)) {
    if ((StaticInit_Guard & 0x1) == 0) {
        StaticInit_Guard |= 0x1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
