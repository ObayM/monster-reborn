#include "../decomp.h"

/* one-time init flag, then registers Static_DoNothing with the exit list */
GAME_FN(0x54bba0, THISCALL, uint32_t, MovieRef_StaticInit5, (void *self)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
