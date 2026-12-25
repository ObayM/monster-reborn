#include "../decomp.h"

/* CRT _commit: flush the OS file handle behind a file descriptor, updating errno/doserrno on failure */
GAME_FN(0x5ce0d0, CDECLCALL, uint32_t, CRT_Commit, (uint32_t fd)) {
    uint32_t *chunk;
    uint32_t off;
    uint32_t error;

    if (fd >= Lowio_HandleCount) goto bad_fd;

    chunk = (uint32_t *)(ADDR(Lowio_Blocks) + ((int32_t)fd >> 5) * 4);
    off = (fd & 0x1f) * 0x24;
    if ((*(uint8_t *)(*chunk + off + 4) & 1) == 0) goto bad_fd;

    CALL(CRT_LockIndexed, fd);
    if ((*(uint8_t *)(*chunk + off + 4) & 1) == 0) goto locked_fail;

    {
        uint32_t handle = CALL(CRT_GetOsHandle, fd);
        if (WIN32(FlushFileBuffers, handle) == 0)
            error = WIN32(GetLastError);
        else
            error = 0;
        if (error != 0) {
            uint32_t *p = (uint32_t *)CALL(Crt_GetDosErrnoPtr);
            *p = error;
            goto locked_fail;
        }
        CALL(CRT_LeaveLock, fd);
        return error;
    }

locked_fail:
    {
        uint32_t *p = (uint32_t *)CALL(Crt_GetErrnoPtr);
        *p = 9;
    }
    error = 0xffffffff;
    CALL(CRT_LeaveLock, fd);
    return error;

bad_fd:
    {
        uint32_t *p = (uint32_t *)CALL(Crt_GetErrnoPtr);
        *p = 9;
    }
    return 0xffffffff;
}
