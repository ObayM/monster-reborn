#include "../decomp.h"

/* CRT lock release: unlocks the static lock slot for ids below 0x14, else leaves the critical section in the given block */
GAME_FN(0x5caf1c, CDECLCALL, uint32_t, CrtUnlock_5caf1c, (int32_t id, uint32_t block)) {
    if (id < 0x14) {
        return CALL(LeaveCriticalSectionByIndex_5c64cf, (uint32_t)(id + 0x1c));
    }
    return CALL_STD(GAME_VAR(uint32_t, 0x5da1f8), block + 0x20);
}
