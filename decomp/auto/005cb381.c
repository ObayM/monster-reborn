#include "../decomp.h"

/* CRT _lseek wrapper: validates the descriptor, locks it, calls the worker, unlocks */
GAME_FN(0x5cb381, CDECLCALL, uint32_t, Crt_SeekFile, (uint32_t fd, uint32_t offset, uint32_t origin)) {
    if (fd < Lowio_HandleCount &&
        (FIELD(uint8_t, (&Lowio_Blocks)[(int32_t)fd >> 5] + (fd & 0x1f) * 0x24, 4) & 1) != 0) {
        uint32_t result;
        CALL(CRT_LockIndexed, fd);
        result = CALL(Crt_SeekFileUnlocked, fd, offset, origin);
        CALL(CRT_LeaveLock, fd);
        return result;
    }
    FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = 9;   /* EBADF */
    FIELD(uint32_t, CALL(Crt_GetDosErrnoPtr), 0) = 0;
    return 0xffffffff;
}
