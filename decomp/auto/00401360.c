#include "../decomp.h"

/* Releases the critical section stored at offset 0x8 of this object */
GAME_FN(0x401360, THISCALL, uint32_t, Session_UnlockHosts, (uint8_t *self)) {
    return WIN32(LeaveCriticalSection, self + 8);
}
