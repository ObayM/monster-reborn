/* New and delete with small block pool */
#include "../pixels.h"

/* one-time init: sets bit 0 of a flag byte and registers callback Static_DoNothing */
GAME_FN(0x54a130, THISCALL, uint32_t, Memory_StaticInit1, (uint32_t self)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}

GAME_EMPTY_INIT(0x54a160, Memory_StaticInit2)

/* one-time init: sets bit 0 of a flag byte and registers callback Static_DoNothing */
GAME_FN(0x54a190, THISCALL, uint32_t, Memory_StaticInit3, (void *self)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}

/* clears the pointer to the memory pool lock */
GAME_FN(0x54a1c0, CDECLCALL, void, Mem_DropLockPointer, (void)) {
    Mem_LockPointer = 0;
}

/* operator new */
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
            Mem_Pool = ADDR(Mem_PoolState);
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
        return ADDR(Mem_PoolState) + slot * 16;
    }
    CALL(Lockable_Leave, &Mem_Lock);
    return CALL(Crt_Malloc, size);
}

/* the exit callback for the memory pool lock */
GAME_FN(0x54a2c0, CDECLCALL, uint32_t, Mem_DestroyLock, (void)) {
    return CALL(Lockable_Destruct, &Mem_Lock);
}

/* operator delete */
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
    Mem_FreeBlocks[index] = block;
    index++;
    Mem_FreeCount = index;
    if (lock != 0)
        CALL(Lockable_Leave, lock);
}

GAME_EMPTY_INIT(0x54a340, Memory_StaticInit4)
GAME_EMPTY_INIT(0x54a370, Memory_StaticInit5)

/* one-time init: set the guard bit and register a no-op exit callback */
GAME_FN(0x54a3a0, THISCALL, uint32_t, Memory_StaticInit6, (void *self)) {
    if (!(StaticInit_Guard & 1))
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
