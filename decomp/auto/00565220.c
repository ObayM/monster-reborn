#include "../decomp.h"

/* decrement timer period refcount; call timeEndPeriod when it reaches zero and a period was set */
GAME_FN(0x565220, CDECLCALL, void, Timer_EndPeriod, (void)) {
    Timer_Count = Timer_Count - 1;
    if (Timer_Count == 0 && Timer_UsesWinmm != 0) {
        WIN32(timeEndPeriod, Timer_MinPeriod);
    }
}
