#include "../decomp.h"

/* Starts at 60 updates a second. */
GAME_FN(0x5456d0, THISCALL, uint32_t, Pace_Construct, (uint32_t self)) {
    CALL(Pace_Init, self, 0x3c);
    return self;
}
