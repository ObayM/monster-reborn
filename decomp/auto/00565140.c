#include "../decomp.h"

/* tail-calls a function with ECX set to a fixed global address */
GAME_FN(0x565140, CDECLCALL, uint32_t, sub_565140, (void)) {
    return CALL(TimerCaps_Init, 0xa53729u);
}
