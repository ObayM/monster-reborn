#include "../decomp.h"

/* waits on an object's handle; returns -1 if no handle, 0 on timeout, 1 otherwise */
GAME_FN(0x5650d0, THISCALL, uint32_t, SyncObj_Wait_5650d0, (uint32_t *self, uint32_t timeout)) {
    uint32_t handle = FIELD(uint32_t, self, 0xc);

    if (handle == 0) {
        return 0xffffffff;
    }
    uint32_t r = CALL_STD(GAME_VAR(uint32_t, 0x5da1bc), handle, timeout);
    return (uint32_t)(r != 0x102);
}
