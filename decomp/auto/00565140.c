#include "../decomp.h"

GAME_FN(0x565140, CDECLCALL, uint32_t, TimerCaps_StaticInit, (void)) {
    return CALL(TimerCaps_Init, ADDR(Timer_CapsInfo));
}
