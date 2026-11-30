#include "../decomp.h"

/* waits for the owned thread handle to finish (unless it is the current thread) and clears it */
GAME_FN(0x564fe0, THISCALL, uint32_t, Thread_Join_564fe0, (void *self)) {
    CALL_THIS(((uint32_t *)FIELD(uint32_t, self, 0))[6], self);
    if (FIELD(uint32_t, self, 8) == 0xffffffff) {
        return 0;
    }
    uint32_t tid = CALL_STD(GAME_VAR(uint32_t, 0x5da18c));
    if (FIELD(uint32_t, self, 8) == tid) {
        return 2;
    }
    uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0x5da1bc), FIELD(uint32_t, self, 8), 0xffffffff);
    FIELD(uint32_t, self, 8) = 0xffffffff;
    return r != 0;
}
