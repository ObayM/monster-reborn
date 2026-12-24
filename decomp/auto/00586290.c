#include "../decomp.h"

/* Checks a table-derived 12-bit value against a field and posts two events on a match. */
GAME_FN(0x586290, CDECLCALL, uint32_t, Event_CheckPost_586290, (uint16_t *p)) {
    uint32_t u = p[1];
    uint32_t idx = ((u >> 1) & 0x1fu) * 0x24u + (u & 1u) * 0x351u;
    uint32_t v = FIELD(uint32_t, (void *)0xa55d74, idx * 4u) & 0xfffu;

    if ((uint16_t)v == p[0]) {
        uint32_t p1 = (u << 15) | 0x94u;
        uint32_t p2 = (u >> 1) & 0x1fu;
        uint8_t g;

        CALL_CDECL(0x5b9170u, p1, p2, 0u, 0u);

        g = GAME_VAR(uint8_t, 0xa577f8);
        uint32_t a3 = (((u >> 1) & 0x1fu) << 8) | (u & 1u);
        uint32_t a4 = ((uint32_t)(uint8_t)(g << 1) << 8) | 0xbu;
        uint32_t r = CALL_CDECL(0x5747e0u, u & 1u, (uint32_t)p[0], a3, a4);
        return r & 0xffff0000u;
    }
    return 0u;
}
