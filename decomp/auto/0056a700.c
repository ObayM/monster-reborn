#include "../decomp.h"

/* per-unit update: resolves a 12-bit id into a slot table and dispatches to slot handlers, then runs two follow-up passes */
GAME_FN(0x56a700, CDECLCALL, uint32_t, sub_56a700, (uint32_t a, int32_t b)) {
    uint32_t idx = a & 1;
    uint32_t *slot = (uint32_t *)(0xa55d74u + (uint32_t)b * 0x90u + idx * 0xd44u);
    uint32_t id = *(uint16_t *)slot & 0xfffu;
    uint32_t r = CALL_CDECL(0x567ad0, id);
    if (r == 0) {
        CALL_CDECL(0x568c00, (*slot >> 12) & 1, slot);
    } else {
        CALL_CDECL(0x568d10, (*slot >> 12) & 1, slot);
    }
    CALL_CDECL(0x56a490, a, b);
    return CALL_CDECL(0x56a5c0, a, b);
}
