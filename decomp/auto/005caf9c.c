#include "../types/crt_file.h"

/* CRT _close on the OS level: closes the handle, frees the descriptor, returns 0 or -1 on error */
GAME_FN(0x5caf9c, CDECLCALL, int32_t, Crt_CloseFd, (uint32_t fd)) {
    uint32_t error = 0;
    if (CALL(CRT_GetOsHandle, fd) != 0xffffffff) {
        if (fd == 1 || fd == 2) {
            uint32_t stderr_handle = CALL(CRT_GetOsHandle, 2);
            if (CALL(CRT_GetOsHandle, 1) == stderr_handle) goto release;    /* stdout and stderr share one OS handle */
        }
        uint32_t os_handle = CALL(CRT_GetOsHandle, fd);
        if (!WIN32(CloseHandle, os_handle)) error = WIN32(GetLastError);
    }
release:
    CALL(CRT_FreeOsfhnd, fd);
    CrtHandle *handle = &((CrtHandle **)(uintptr_t)&Lowio_Blocks)[(int32_t)fd >> 5][fd & 0x1f];
    handle->flags = 0;
    if (error == 0) return 0;
    CALL(Errno_MapOsError, error);
    return -1;
}
