#include "../decomp.h"

/* resizes an open file (fd) to `length` bytes, restoring the file position; returns 0 or -1 */
GAME_FN(0x5cf45a, CDECLCALL, int32_t, File_SetLength, (uint32_t fd, int32_t length)) {
    uint8_t buf[0x1000];
    int32_t saved_pos = (int32_t)CALL(Crt_SeekFileUnlocked, fd, 0, 1); /* SEEK_CUR */
    if (saved_pos == -1) return -1;
    int32_t file_end = (int32_t)CALL(Crt_SeekFileUnlocked, fd, 0, 2); /* SEEK_END */
    if (file_end == 0xffffffffu) return -1;
    int32_t remaining = length - file_end;
    int32_t result = 0;

    if (remaining < 0) {
        CALL(Crt_SeekFileUnlocked, fd, length, 0); /* SEEK_SET */
        uint32_t handle = CALL(CRT_GetOsHandle, fd);
        result = WIN32(SetEndOfFile, handle) ? 0 : -1;
        if (result == -1) {
            *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0xd; /* EACCES */
            uint32_t last_error = WIN32(GetLastError);
            *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = last_error;
        }
    } else if (remaining > 0) {
        CALL(Crt_MemSet, buf, 0, 0x1000);
        uint32_t old_mode = CALL(File_SetModeFlag, fd, 0x8000);
        while (remaining > 0) {
            int32_t written = (int32_t)CALL(Crt_WriteFileUnlocked, fd, buf, remaining < 0x1000 ? remaining : 0x1000);
            if (written == -1) {
                if (*(uint32_t *)CALL(Crt_GetDosErrnoPtr) == 5)
                    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 0xd; /* EACCES */
                result = -1;
                break;
            }
            remaining -= written;
        }
        CALL(File_SetModeFlag, fd, old_mode);
    }

    CALL(Crt_SeekFileUnlocked, fd, saved_pos, 0); /* SEEK_SET */
    return result;
}
