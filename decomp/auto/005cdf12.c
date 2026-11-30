#include "../decomp.h"

/* CRT _set_osfhnd: associate an OS handle with a CRT file descriptor */
GAME_FN(0x5cdf12, CDECLCALL, uint32_t, SetOsfHandle_5cdf12, (uint32_t fd, uint32_t handle)) {
    if (fd < GAME_VAR(uint32_t, 0xa586c0)) {
        uint32_t *slot = &GAME_VAR(uint32_t, 0xa585c0 + (((int32_t)fd >> 5) * 4));
        uint32_t off = (fd & 0x1f) * 0x24;
        if (FIELD(int32_t, *slot, off) == -1) {
            if (GAME_VAR(int32_t, 0x5f0ee4) == 1) {
                if (fd == 0) {
                    CALL_STD(GAME_VAR(uint32_t, 0x5da0b0), 0xfffffff6, handle);
                } else if (fd == 1) {
                    CALL_STD(GAME_VAR(uint32_t, 0x5da0b0), 0xfffffff5, handle);
                } else if (fd == 2) {
                    CALL_STD(GAME_VAR(uint32_t, 0x5da0b0), 0xfffffff4, handle);
                }
            }
            FIELD(uint32_t, GAME_VAR(uint32_t, (uint32_t)slot), off) = handle;
            return 0;
        }
    }
    *(uint32_t *)CALL_CDECL(0x5c8513) = 9;
    *(uint32_t *)CALL_CDECL(0x5c851c) = 0;
    return 0xffffffff;
}
