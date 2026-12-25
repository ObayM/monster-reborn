#include "../decomp.h"

/* CRT _close-like: closes OS handle for fd, clears its flags, returns 0 or -1 on error */
GAME_FN(0x5caf9c, CDECLCALL, int32_t, Crt_CloseFd, (uint32_t fd)) {
    uint32_t err;
    uint32_t h = CALL(osfhandle_5ce00d, fd);
    if (h != 0xffffffff) {
        if (fd == 1 || fd == 2) {
            uint32_t h2 = CALL(osfhandle_5ce00d, 2);
            uint32_t h1 = CALL(osfhandle_5ce00d, 1);
            if (h1 == h2) {
                err = 0;
                goto done;
            }
        }
        {
            uint32_t hh = CALL(osfhandle_5ce00d, fd);
            uint32_t ok = CALL_STD(GAME_VAR(uint32_t, 0x5da1c0), hh);
            if (ok == 0) {
                err = CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));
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
        uint32_t *tbl = GAME_VAR(uint32_t *, 0xa585c0 + (((int32_t)fd >> 5) * 4));
        FIELD(uint8_t, tbl, (fd & 0x1f) * 0x24 + 4) = 0;
    }
    if (err == 0) {
        return 0;
    }
    CALL(DosMapErr_5c84a0, err);
    return -1;
}
