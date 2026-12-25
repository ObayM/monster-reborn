#include "../decomp.h"

/* sets a one-time guard bit, then registers Static_DoNothing via Exit_Register */
GAME_FN(0x55c0b0, THISCALL, uint32_t, Random_StaticInit2, (void *self)) {
    (void)self;
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
