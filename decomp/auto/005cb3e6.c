#include "../decomp.h"

/* CRT _lseek: seek on a file descriptor, clearing the EOF flag on success */
GAME_FN(0x5cb3e6, CDECLCALL, int32_t, Crt_SeekFileUnlocked, (uint32_t fd, int32_t offset, uint32_t origin)) {
    uint32_t h = CALL(CRT_GetOsHandle, fd);
    uint32_t pos;
    uint32_t err;
    if (h == 0xffffffff) {
        FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = 9;
        return -1;
    }
    pos = WIN32(SetFilePointer, h, offset, 0, origin);
    if (pos == 0xffffffff) {
        err = WIN32(GetLastError);
    } else {
        err = 0;
    }
    if (err == 0) {
        uint32_t tbl = GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((int32_t)fd >> 5) * 4);
        FIELD(uint8_t, tbl, (fd & 0x1f) * 0x24 + 4) &= 0xfd;
        return (int32_t)pos;
    }
    CALL(Errno_MapOsError, err);
    return -1;
}
