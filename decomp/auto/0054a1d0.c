#include "../decomp.h"

/* operator new: a 16-byte block from a 4096-slot pool once it is ready, Crt_Malloc otherwise */
GAME_FN(0x54a1d0, CDECLCALL, uint32_t, Mem_Alloc, (uint32_t size)) {
    uint32_t *count = &Mem_FreeCount;
    uint32_t *free_slots = count + 1;
    if (!(Mem_LockFlags & 1)) {
        Mem_LockFlags |= 1;
        CALL(Lockable_Construct, &Mem_Lock);
        CALL(Exit_Register, AT_Mem_DestroyLock);
    }
    if (!Mem_PoolReady) {
        CALL(Lockable_Enter, &Mem_Lock);
        if (!Mem_PoolReady) {
            *count = 4096;
            for (int i = 0; i < 4096; i++) free_slots[i] = i;
            Mem_Pool = 0xa3ee38;
            Mem_PoolReady = 1;
            Mem_LockPointer = ADDR(Mem_Lock);
            CALL(Exit_Register, AT_Mem_DropLockPointer);
        }
        CALL(Lockable_Leave, &Mem_Lock);
    }

    CALL(Lockable_Enter, &Mem_Lock);
    if (*count && size <= 16) {
        uint32_t slot = free_slots[*count - 1];
        --*count;
        CALL(Lockable_Leave, &Mem_Lock);
        return 0xa3ee38 + slot * 16;
    }
    CALL(Lockable_Leave, &Mem_Lock);
    return CALL(Crt_Malloc, size);
}
