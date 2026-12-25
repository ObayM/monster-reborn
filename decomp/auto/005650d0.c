#include "../decomp.h"

/* waits on an object's handle; returns -1 if no handle, 0 on timeout, 1 otherwise */
GAME_FN(0x5650d0, THISCALL, uint32_t, SyncObj_Wait, (uint32_t *self, uint32_t timeout)) {
    uint32_t handle = FIELD(uint32_t, self, 0xc);

    if (handle == 0) {
        return 0xffffffff;
    }
    uint32_t r = WIN32(WaitForSingleObject, handle, timeout);
    return (uint32_t)(r != 0x102);
}
