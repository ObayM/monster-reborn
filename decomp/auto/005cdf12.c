#include "../decomp.h"

/* CRT _set_osfhnd: associate an OS handle with a CRT file descriptor */
GAME_FN(0x5cdf12, CDECLCALL, uint32_t, CRT_SetOsHandle, (uint32_t fd, uint32_t handle)) {
    if (fd < Lowio_HandleCount) {
        uint32_t *slot = &GAME_VAR(uint32_t, ADDR(Lowio_Blocks) + (((int32_t)fd >> 5) * 4));
        uint32_t off = (fd & 0x1f) * 0x24;
        if (FIELD(int32_t, *slot, off) == -1) {
            if (GAME_VAR(int32_t, ADDR(Crt_AppType)) == 1) {
                if (fd == 0) {
                    WIN32(SetStdHandle, 0xfffffff6, handle);
                } else if (fd == 1) {
                    WIN32(SetStdHandle, 0xfffffff5, handle);
                } else if (fd == 2) {
                    WIN32(SetStdHandle, 0xfffffff4, handle);
                }
            }
            FIELD(uint32_t, GAME_VAR(uint32_t, (uint32_t)slot), off) = handle;
            return 0;
        }
    }
    *(uint32_t *)CALL(Crt_GetErrnoPtr) = 9;
    *(uint32_t *)CALL(Crt_GetDosErrnoPtr) = 0;
    return 0xffffffff;
}
