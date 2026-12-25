#include "../decomp.h"

GAME_FN(0x565320, THISCALL, uint32_t, Timer_Construct, (uint32_t *self)) {
    uint32_t local_8[2];
    uint32_t *local_c;
    self[0] = STR(0x5dcdf4, "`SV");
    local_c = self;
    CALL(TimerSet_Insert, 0xa53718, local_8, &local_c);
    CALL(Timer_Reset, self);
    return (uint32_t)self;
}
