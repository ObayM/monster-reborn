#include "../decomp.h"

/* CRT _get_osfhandle: returns the OS handle for a file descriptor, or -1 with errno set to EBADF */
GAME_FN(0x5ce00d, CDECLCALL, uint32_t, CRT_GetOsHandle, (uint32_t fd)) {
    if (fd < Lowio_HandleCount) {
        uint32_t table = GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + ((int32_t)fd >> 5) * 4);
        uint8_t *entry = (uint8_t *)table + (fd & 0x1f) * 0x24;
        if (FIELD(uint8_t, entry, 4) & 1) {
            return FIELD(uint32_t, entry, 0);
        }
    }
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
    *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
    return 0xffffffff;
}
