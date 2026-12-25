#include "../decomp.h"

/* releases the lock on global critical section Lockit_CritSec when the global state equals 2 */
GAME_FN(0x5c1ec9, CDECLCALL, void, CritSec_Leave, (void)) {
    if (Lockit_State == 2) {
        WIN32(LeaveCriticalSection, (void *)0xa538d0);
    }
}
