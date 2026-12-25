#include "../decomp.h"

/* one-time init: sets a "registered" flag byte, then registers callback Static_DoNothing */
GAME_FN(0x493f80, CDECLCALL, uint32_t, ThreadObject_StaticInit2, (void)) {
    if (!(StaticInit_Guard & 1))
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
