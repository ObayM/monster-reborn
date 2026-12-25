#include "../decomp.h"

/* Locks the indexed table entry, invokes the handler, then releases the lock. */
GAME_FN(0x5cd4f7, CDECLCALL, uint32_t, Crt_WriteFile, (uint32_t fd, char *buf, uint32_t count)) {
    if (fd >= Lowio_HandleCount) {
        *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
        *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
        return 0xffffffff;
    }
    uint32_t block = (&Lowio_Blocks)[(int32_t)fd >> 5];
    if (!(FIELD(uint8_t, (uint8_t *)block + (fd & 0x1f) * 0x24, 4) & 1)) {
        *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
        *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
        return 0xffffffff;
    }
    uint32_t result;
    CALL(CRT_LockIndexed, fd);
    result = CALL(Crt_WriteFileUnlocked, fd, buf, count);
    CALL(CRT_LeaveLock, fd);
    return result;
}
