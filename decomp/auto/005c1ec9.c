#include "../decomp.h"

/* releases the lock on global critical section 0xa538d0 when the global state equals 2 */
GAME_FN(0x5c1ec9, CDECLCALL, void, sub_5c1ec9, (void)) {
    if (GAME_VAR(uint32_t, 0xa538e8) == 2) {
        WIN32(LeaveCriticalSection, (void *)0xa538d0);
    }
}
