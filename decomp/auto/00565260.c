#include "../decomp.h"

GAME_FN(0x565260, CDECLCALL, uint32_t, TimerList_Construct, (void)) {
    return CALL(TimerSet_Init, (void *)ADDR(Timer_Set), &ORIG_STACK(uint8_t, 3), &ORIG_STACK(uint8_t, 2));
}
