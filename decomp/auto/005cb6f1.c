#include "../decomp.h"

/* CRT-style wrapper: validates fd, locks it, calls the inner worker (e.g. _write/_read nolock), unlocks */
GAME_FN(0x5cb6f1, CDECLCALL, uint32_t, sub_5cb6f1, (uint32_t fd, uint32_t a2, uint32_t a3)) {
    if (fd < GAME_VAR(uint32_t, 0xa586c0)) {
        uint32_t tbl = GAME_VAR(uint32_t, 0xa585c0 + (((int32_t)fd >> 5) * 4));
        if (FIELD(uint8_t, tbl, 4 + (fd & 0x1f) * 0x24) & 1) {
            uint32_t r;
            CALL_CDECL(0x5ce04f, fd);
            r = CALL_CDECL(0x5cb756, fd, a2, a3);
            CALL_CDECL(0x5ce0ae, fd);
            return r;
        }
    }
    FIELD(uint32_t, CALL_CDECL(0x5c8513), 0) = 9;
    FIELD(uint32_t, CALL_CDECL(0x5c851c), 0) = 0;
    return 0xffffffff;
}
