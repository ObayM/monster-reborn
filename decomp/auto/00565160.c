#include "../decomp.h"

GAME_FN(0x565160, CDECLCALL, uint32_t, InitTimerCaps_565160, (void)) {
    guest_shift(4);   /* a jmp */
    return CALL(TimerCaps_Init, 0xa53728);
}
