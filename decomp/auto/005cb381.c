#include "../decomp.h"

/* CRT _write-like wrapper: validates fd, locks it, calls the worker, unlocks */
GAME_FN(0x5cb381, CDECLCALL, uint32_t, Crt_SeekFile, (uint32_t fd, uint32_t a, uint32_t b)) {
    if (fd < Lowio_HandleCount &&
        (FIELD(uint8_t, FIELD(uint32_t, ADDR(Lowio_Blocks) + (((int32_t)fd >> 5) * 4), 0), 4 + (fd & 0x1f) * 0x24) & 1) != 0) {
        uint32_t r;
        CALL(CRT_LockIndexed, fd);
        r = CALL(Crt_SeekFileUnlocked, fd, a, b);
        CALL(CRT_LeaveLock, fd);
        return r;
    }
    FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = 9;
    FIELD(uint32_t, CALL(Crt_GetDosErrnoPtr), 0) = 0;
    return 0xffffffff;
}
