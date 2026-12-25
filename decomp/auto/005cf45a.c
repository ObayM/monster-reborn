#include "../decomp.h"

/* resizes an open file (fd) to `length` bytes, restoring the file position; returns 0 or -1 */
GAME_FN(0x5cf45a, CDECLCALL, int32_t, File_SetLength, (uint32_t fd, int32_t length)) {
    uint8_t buf[0x1000];
    int32_t saved_pos;
    int32_t remaining;
    int32_t result = 0;
    uint32_t end_pos;
    uint32_t oldmode;

    saved_pos = (int32_t)CALL(Crt_SeekFileUnlocked, fd, 0, 1); /* SEEK_CUR */
    if (saved_pos == -1) return -1;

    end_pos = CALL(Crt_SeekFileUnlocked, fd, 0, 2); /* SEEK_END */
    if (end_pos == 0xffffffffu) return -1;

    remaining = length - (int32_t)end_pos;

    if (remaining < 0) {
        uint32_t h, ok;
        CALL(Crt_SeekFileUnlocked, fd, length, 0); /* SEEK_SET */
        h = CALL(CRT_GetOsHandle, fd);
        ok = WIN32(SetEndOfFile, h); /* SetEndOfFile */
        result = (ok != 0) ? 0 : -1;
        if (result == -1) {
            uint32_t *p1 = (uint32_t *)CALL(Crt_GetErrnoPtr);
            *p1 = 0xd;
            {
                uint32_t last = WIN32(GetLastError); /* GetLastError */
                uint32_t *p2 = (uint32_t *)CALL(Crt_GetDosErrnoPtr);
                *p2 = last;
            }
        }
    } else if (remaining > 0) {
        CALL(Crt_MemSet, buf, 0, 0x1000);
        oldmode = CALL(File_SetModeFlag, fd, 0x8000);
        for (;;) {
            uint32_t chunk = (remaining >= 0x1000) ? 0x1000u : (uint32_t)remaining;
            int32_t n = (int32_t)CALL(Crt_WriteFileUnlocked, fd, buf, chunk);
            if (n == -1) {
                uint32_t *perr = (uint32_t *)CALL(Crt_GetDosErrnoPtr);
                if (*perr == 5) {
                    uint32_t *p1 = (uint32_t *)CALL(Crt_GetErrnoPtr);
                    *p1 = 0xd;
                }
                result = -1;
                break;
            }
            remaining -= n;
            if (remaining <= 0) break;
        }
        CALL(File_SetModeFlag, fd, oldmode);
    }

    CALL(Crt_SeekFileUnlocked, fd, saved_pos, 0); /* SEEK_SET */
    return result;
}
