#include "../decomp.h"

/* sets a one-time init flag and registers a function pointer callback */
GAME_FN(0x48e490, CDECLCALL, uint32_t, TutorialMenu_StaticInit, (void)) {
    uint8_t flags = StaticInit_Guard;
    if ((flags & 1) == 0) {
        flags |= 1;
        StaticInit_Guard = flags;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
