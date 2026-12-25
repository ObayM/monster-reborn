#include "../pixels.h"

/* operator delete: pool blocks go back to the free list, others to Crt_Free */
GAME_FN(0x54a2d0, CDECLCALL, void, Mem_Free, (uint32_t pointer)) {
    uint32_t offset = pointer - Mem_Pool;
    uint32_t lock = Mem_LockPointer;
    if (lock != 0) {
        CALL(Lockable_Enter, lock);
        lock = Mem_LockPointer;
    }
    if ((int32_t)offset < 0 || (int32_t)offset >= 0x10000) {
        if (lock != 0)
            CALL(Lockable_Leave, lock);
        CALL(Crt_Free, pointer);
        return;
    }
    int32_t adjust = ((int32_t)offset >> 31) & 0xf;
    uint32_t block = (uint32_t)(((int32_t)offset + adjust) >> 4);
    uint32_t index = Mem_FreeCount;
    ((uint32_t *)0xa4ee5c)[index] = block;
    index++;
    Mem_FreeCount = index;
    if (lock != 0)
        CALL(Lockable_Leave, lock);
}
