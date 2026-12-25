#include "../decomp.h"

GAME_FN(0x565320, THISCALL, uint32_t, Timer_Construct, (uint32_t *self)) {
    uint32_t out[2];
    uint32_t key = (uint32_t)self;
    self[0] = ADDR(Timer_Vtable);
    CALL(TimerSet_Insert, ADDR(Timer_Set), out, &key);
    CALL(Timer_Reset, self);
    return (uint32_t)self;
}
