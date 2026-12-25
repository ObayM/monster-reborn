#include "../decomp.h"

/* at exit: deletes the global critical section if it was fully created */
GAME_FN(0x5c1eab, CDECLCALL, void, CritSec_DeleteAtExit, (void)) {
    if (WIN32(InterlockedExchange, ADDR(Lockit_State), 3) == 2) {
        WIN32(DeleteCriticalSection, ADDR(Lockit_CritSec));
    }
}
