#include "../decomp.h"

GAME_FN(0x565280, CDECLCALL, uint32_t, TimerList_DestroyAtExit, (void)) {
    return CALL(Exit_Register, (void *)AT_TimerList_Destroy);
}
