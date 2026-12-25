#include "../decomp.h"

/* operator new */
GAME_FN(0x54a1d0, CDECLCALL, uint32_t, Mem_Alloc, (uint32_t size)) {
    uint32_t lock = 0xa4ee38, blocks = 0xa3ee38, *count = &Mem_FreeCount, *free_blocks = count + 1;
    if (!(Mem_LockFlags & 1)) {
        Mem_LockFlags |= 1;
        CALL(Lockable_Construct, lock);
        CALL(Exit_Register, AT_Mem_DestroyLock);
    }
    if (!Mem_PoolReady) {
        CALL(Lockable_Enter, lock);
        if (!Mem_PoolReady) {
            *count = 4096;
            for (int i = 0; i < 4096; i++) free_blocks[i] = i;
            Mem_Pool = blocks;
            Mem_PoolReady = 1;
            Mem_LockPointer = lock;
            CALL(Exit_Register, AT_Mem_DropLockPointer);
        }
        CALL(Lockable_Leave, lock);
    }

    CALL(Lockable_Enter, lock);
    if (*count && size <= 16) {
        uint32_t block = free_blocks[*count - 1];
        --*count;
        CALL(Lockable_Leave, lock);
        return blocks + block * 16;
    }
    CALL(Lockable_Leave, lock);
    return CALL(Crt_Malloc, size);
}
