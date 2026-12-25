#include "../decomp.h"

/* releases and closes the mutex handle stored at +4, then clears it */
GAME_FN(0x54d550, THISCALL, void, Mutex_Release, (void *self)) {
    if (FIELD(uint32_t, self, 4) != 0) {
        WIN32(ReleaseMutex, FIELD(uint32_t, self, 4));
        WIN32(CloseHandle, FIELD(uint32_t, self, 4));
        FIELD(uint32_t, self, 4) = 0;
    }
}
