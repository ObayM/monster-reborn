#include "../decomp.h"

GAME_FN(0x565140, CDECLCALL, uint32_t, StaticInit_565140, (void)) {
    return CALL(TimerCaps_Init, 0xa53729u);
}
