#include "../decomp.h"

/* waits for the owned thread handle to finish (unless it is the current thread) and clears it */
GAME_FN(0x564fe0, THISCALL, uint32_t, Thread_Join, (void *self)) {
    CALL_THIS(((uint32_t *)FIELD(uint32_t, self, 0))[6], self);
    if (FIELD(uint32_t, self, 8) == 0xffffffff) {
        return 0;
    }
    uint32_t current_tid = WIN32(GetCurrentThreadId);
    if (FIELD(uint32_t, self, 8) == current_tid) {
        return 2;
    }
    uint32_t wait_result = WIN32(WaitForSingleObject, FIELD(uint32_t, self, 8), 0xffffffff);
    FIELD(uint32_t, self, 8) = 0xffffffff;
    return wait_result != 0;
}
