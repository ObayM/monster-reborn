#include "../decomp.h"

/* 1 the event was set, 0 time is up, -1 there is none. */
GAME_FN(0x5650d0, THISCALL, uint32_t, Thread_WaitForStop, (uint32_t *self, uint32_t timeout)) {
    uint32_t handle = FIELD(uint32_t, self, 0xc);
    if (handle == 0) {
        return 0xffffffff;
    }
    uint32_t wait_result = WIN32(WaitForSingleObject, handle, timeout);
    return wait_result != 0x102;
}
