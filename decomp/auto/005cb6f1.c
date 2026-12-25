#include "../decomp.h"

/* CRT-style wrapper: validates fd, locks it, calls the inner worker (e.g. _write/_read nolock), unlocks */
GAME_FN(0x5cb6f1, CDECLCALL, uint32_t, Crt_ReadLocked, (uint32_t fd, uint32_t a2, uint32_t a3)) {
    if (fd < Lowio_HandleCount) {
        uint32_t tbl = GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + (((int32_t)fd >> 5) * 4));
        if (FIELD(uint8_t, tbl, 4 + (fd & 0x1f) * 0x24) & 1) {
            uint32_t r;
            CALL(CRT_LockIndexed, fd);
            r = CALL(CRT_Read, fd, a2, a3);
            CALL(CRT_LeaveLock, fd);
            return r;
        }
    }
    FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = 9;
    FIELD(uint32_t, CALL(Crt_GetDosErrnoPtr), 0) = 0;
    return 0xffffffff;
}
