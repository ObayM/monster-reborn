#include "../decomp.h"

GAME_FN(0x565160, CDECLCALL, uint32_t, TimerCaps_StaticInit2, (void)) {
    guest_shift(4);   /* a jmp */
    return CALL(TimerCaps_Init, ADDR(Timer_Caps));
}
