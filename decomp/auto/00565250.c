#include "../decomp.h"

GAME_FN(0x565250, CDECLCALL, uint32_t, TimerList_StaticInit, (void)) {
    CALL(TimerList_Construct);
    return CALL(TimerList_DestroyAtExit);
}
