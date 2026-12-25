#include "../types/crt_file.h"

/* The C library's _lseek without the lock: moves the file position and clears the end of file flag. */
GAME_FN(0x5cb3e6, CDECLCALL, int32_t, Crt_SeekFileUnlocked, (uint32_t fd, int32_t offset, uint32_t origin)) {
    uint32_t os_handle = CALL(CRT_GetOsHandle, fd);
    uint32_t position;
    uint32_t error;
    if (os_handle == 0xffffffff) {
        FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = 9;
        return -1;
    }
    position = WIN32(SetFilePointer, os_handle, offset, 0, origin);
    if (position == 0xffffffff) {
        error = WIN32(GetLastError);
    } else {
        error = 0;
    }
    if (error == 0) {
        uint32_t block = GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((int32_t)fd >> 5) * 4);
        FIELD(uint8_t, block, (fd & 0x1f) * sizeof(CrtHandle) + offsetof(CrtHandle, flags)) &= 0xfd;
        return (int32_t)position;
    }
    CALL(Errno_MapOsError, error);
    return -1;
}
