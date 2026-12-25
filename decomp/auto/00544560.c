#include "../decomp.h"

/* sets a one-time init flag and registers an exit callback */
GAME_FN(0x544560, CDECLCALL, uint32_t, WindowFinder_StaticInit1, (void)) {
    if ((StaticInit_Guard & 1) == 0)
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
