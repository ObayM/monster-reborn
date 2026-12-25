#include "../decomp.h"

/* CRT-style wrapper: validates fd, locks it, calls the inner worker (e.g. _write/_read nolock), unlocks */
GAME_FN(0x5cb6f1, CDECLCALL, uint32_t, Crt_ReadLocked, (uint32_t fd, char *buf, uint32_t count)) {
    if (fd < Lowio_HandleCount) {
        uint8_t *entry = (uint8_t *)GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((int32_t)fd >> 5) * 4);
        if (FIELD(uint8_t, entry, 4 + (fd & 0x1f) * 0x24) & 1) {
            uint32_t result;
            CALL(CRT_LockIndexed, fd);
            result = CALL(CRT_Read, fd, buf, count);
            CALL(CRT_LeaveLock, fd);
            return result;
        }
    }
    FIELD(uint32_t, CALL(Crt_GetErrnoPtr), 0) = 9;
    FIELD(uint32_t, CALL(Crt_GetDosErrnoPtr), 0) = 0;
    return 0xffffffff;
}
