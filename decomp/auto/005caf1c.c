#include "../decomp.h"

/* CRT lock release: unlocks the static lock slot for ids below 0x14, else leaves the critical section in the given block */
GAME_FN(0x5caf1c, CDECLCALL, uint32_t, Crt_UnlockEntry, (int32_t id, uint32_t block)) {
    if (id < 0x14) {
        return CALL(Crt_Unlock, (uint32_t)(id + 0x1c));
    }
    return WIN32(LeaveCriticalSection, block + 0x20);
}
