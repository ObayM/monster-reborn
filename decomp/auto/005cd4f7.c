#include "../decomp.h"

/* Locks the indexed table entry, invokes the handler, then releases the lock. */
GAME_FN(0x5cd4f7, CDECLCALL, uint32_t, Crt_WriteFile,
        (uint32_t index, uint32_t arg2, uint32_t arg3)) {
    if (index < Lowio_HandleCount) {
        uint32_t block = (&Lowio_Blocks)[(int32_t)index >> 5];
        uint8_t flags = *(uint8_t *)(block + (index & 0x1f) * 0x24 + 4);
        if ((flags & 1) != 0) {
            uint32_t result;
            CALL(CRT_LockIndexed, index);
            result = CALL(Crt_WriteFileUnlocked, index, arg2, arg3);
            CALL(CRT_LeaveLock, index);
            return result;
        }
    }
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
    *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
    return 0xffffffffu;
}
