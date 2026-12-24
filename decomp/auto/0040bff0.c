#include "../decomp.h"

/* Scans an input queue for an event matching the configured code, then clears a status flag */
GAME_FN(0x40bff0, CDECLCALL, uint32_t, sub_40bff0, (void)) {
    uint16_t target = GAME_VAR(uint16_t, 0xa550a2);
    uint32_t i;

    CALL_CDECL(0x449e10);
    i = CALL_CDECL(0x449e20);
    while (i == 0) {
        uint32_t p;

        CALL_CDECL(0x449e00);
        p = CALL_CDECL(0x449df0);
        if (*(uint16_t *)p == 0xfa) {
            uint32_t q = CALL_CDECL(0x449df0);
            if (*(uint16_t *)(q + 2) == target)
                goto done;
        }
        i = CALL_CDECL(0x449e20);
    }
    CALL_CDECL(0x449e10);

done: {
    uint32_t v = GAME_VAR(uint32_t, 0xa558ac);
    v &= 0xffffbfffu;
    GAME_VAR(uint32_t, 0xa558ac) = v;
    return v;
}
}
