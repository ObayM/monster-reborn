#include "../decomp.h"

/* CRT _commit: flush the OS file handle behind a file descriptor, updating errno/doserrno on failure */
GAME_FN(0x5ce0d0, CDECLCALL, uint32_t, CRT_Commit, (uint32_t fd)) {
    uint32_t *chunk;
    uint32_t off;
    uint32_t esi;

    if (fd >= Lowio_HandleCount) goto badfd;

    chunk = (uint32_t *)(ADDR(Lowio_Blocks) + ((int32_t)fd >> 5) * 4);
    off = (fd & 0x1f) * 0x24;
    if ((*(uint8_t *)(*chunk + off + 4) & 1) == 0) goto badfd;

    CALL(CRT_LockIndexed, fd);
    if ((*(uint8_t *)(*chunk + off + 4) & 1) == 0) goto fail_locked;

    {
        uint32_t h = CALL(CRT_GetOsHandle, fd);
        if (WIN32(FlushFileBuffers, h) == 0)
            esi = WIN32(GetLastError);
        else
            esi = 0;
        if (esi != 0) {
            uint32_t *p = (uint32_t *)CALL(Crt_GetDosErrnoPtr);
            *p = esi;
            goto fail_locked;
        }
        CALL(CRT_LeaveLock, fd);
        return esi;
    }

fail_locked:
    {
        uint32_t *p = (uint32_t *)CALL(Crt_GetErrnoPtr);
        *p = 9;
    }
    esi = 0xffffffff;
    CALL(CRT_LeaveLock, fd);
    return esi;

badfd:
    {
        uint32_t *p = (uint32_t *)CALL(Crt_GetErrnoPtr);
        *p = 9;
    }
    return 0xffffffff;
}
