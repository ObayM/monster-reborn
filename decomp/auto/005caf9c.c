#include "../decomp.h"

/* CRT _close-like: closes OS handle for fd, clears its flags, returns 0 or -1 on error */
GAME_FN(0x5caf9c, CDECLCALL, int32_t, Crt_CloseFd, (uint32_t fd)) {
    uint32_t err;
    uint32_t h = CALL(CRT_GetOsHandle, fd);
    if (h != 0xffffffff) {
        if (fd == 1 || fd == 2) {
            uint32_t h2 = CALL(CRT_GetOsHandle, 2);
            uint32_t h1 = CALL(CRT_GetOsHandle, 1);
            if (h1 == h2) {
                err = 0;
                goto done;
            }
        }
        {
            uint32_t hh = CALL(CRT_GetOsHandle, fd);
            uint32_t ok = WIN32(CloseHandle, hh);
            if (ok == 0) {
                err = WIN32(GetLastError);
            } else {
                err = 0;
            }
        }
    } else {
        err = 0;
    }
done:
    CALL(CRT_FreeOsfhnd, fd);
    {
        uint32_t *tbl = GAME_VAR(uint32_t *, ADDR(Lowio_Blocks) + (((int32_t)fd >> 5) * 4));
        FIELD(uint8_t, tbl, (fd & 0x1f) * 0x24 + 4) = 0;
    }
    if (err == 0) {
        return 0;
    }
    CALL(Errno_MapOsError, err);
    return -1;
}
