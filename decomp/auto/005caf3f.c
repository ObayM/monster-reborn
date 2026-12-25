#include "../types/crt_file.h"

/* CRT _close(fd): validates the handle, locks it, closes it, unlocks it */
GAME_FN(0x5caf3f, CDECLCALL, uint32_t, CRT_Close, (uint32_t fd)) {
    if (fd < Lowio_HandleCount) {
        CrtHandle *handle = &((CrtHandle **)(uintptr_t)&Lowio_Blocks)[(int32_t)fd >> 5][fd & 0x1f];
        if (handle->flags & 1) {
            uint32_t result;
            CALL(CRT_LockIndexed, fd);
            result = CALL(Crt_CloseFd, fd);
            CALL(CRT_LeaveLock, fd);
            return result;
        }
    }
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
    *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
    return 0xffffffff;
}
