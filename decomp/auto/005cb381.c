#include "../decomp.h"

/* CRT _write-like wrapper: validates fd, locks it, calls the worker, unlocks */
GAME_FN(0x5cb381, CDECLCALL, uint32_t, sub_5cb381, (uint32_t fd, uint32_t a, uint32_t b)) {
    if (fd < GAME_VAR(uint32_t, 0xa586c0) &&
        (FIELD(uint8_t, FIELD(uint32_t, 0xa585c0 + (((int32_t)fd >> 5) * 4), 0), 4 + (fd & 0x1f) * 0x24) & 1) != 0) {
        uint32_t r;
        CALL_CDECL(0x5ce04f, fd);
        r = CALL_CDECL(0x5cb3e6, fd, a, b);
        CALL_CDECL(0x5ce0ae, fd);
        return r;
    }
    FIELD(uint32_t, CALL_CDECL(0x5c8513), 0) = 9;
    FIELD(uint32_t, CALL_CDECL(0x5c851c), 0) = 0;
    return 0xffffffff;
}
