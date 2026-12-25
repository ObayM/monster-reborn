#include "../decomp.h"

/* sets a one-time guard bit, then registers Static_DoNothing via Exit_Register */
GAME_FN(0x55c0b0, THISCALL, uint32_t, Random_StaticInit2, (void *self)) {
    uint8_t flag = StaticInit_Guard;
    (void)self;
    if ((flag & 1) == 0) {
        StaticInit_Guard = flag | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
