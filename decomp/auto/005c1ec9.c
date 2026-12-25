#include "../decomp.h"

/* releases the global critical section, if it was fully created */
GAME_FN(0x5c1ec9, CDECLCALL, void, CritSec_Leave, (void)) {
    if (Lockit_State == 2) {
        WIN32(LeaveCriticalSection, ADDR(Lockit_CritSec));
    }
}
