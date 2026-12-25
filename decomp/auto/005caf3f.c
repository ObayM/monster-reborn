#include "../decomp.h"

/* CRT _close(fd): validates the handle, locks it, closes it, unlocks it */
GAME_FN(0x5caf3f, CDECLCALL, uint32_t, CRT_Close, (uint32_t fd)) {
    if (fd < GAME_VAR(uint32_t, 0xa586c0)) {
        uint32_t tbl = GAME_VAR(uint32_t, 0xa585c0 + ((int32_t)fd >> 5) * 4);
        if (FIELD(uint8_t, tbl, ((fd & 0x1f) * 9) * 4 + 4) & 1) {
            uint32_t r;
            CALL(CRT_LockIndexed, fd);
            r = CALL(Crt_CloseFd, fd);
            CALL(CRT_LeaveLock, fd);
            return r;
        }
    }
    *(uint32_t *)CALL(sub_5c8513) = 9;
    *(uint32_t *)CALL(sub_5c851c) = 0;
    return 0xffffffff;
}
