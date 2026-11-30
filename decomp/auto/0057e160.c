#include "../decomp.h"

/* fills a 3-halfword record from a table entry indexed by (param_3&1, param_4), then dispatches on a flag in that entry */
GAME_FN(0x57e160, CDECLCALL, uint32_t, sub_57e160_57e160, (uint16_t *p1, uint32_t p2, uint32_t p3, uint32_t p4)) {
    uint32_t u = p3 & 1;
    uint32_t ent = 0xa55d74 + u * 0xd44 + p4 * 0x90;
    uint16_t old1 = p1[1];
    uint16_t old2;
    uint32_t d;
    uint32_t v;

    p1[0] = (uint16_t)(GAME_VAR(uint16_t, ent) & 0xfff);

    v = (((uint32_t)(p2 != p3) << 13) | (p4 & 0x1f)) << 1;
    p1[1] = (uint16_t)(v | (((uint32_t)old1 & 0xbfc0) ^ u));

    old2 = p1[2];
    d = GAME_VAR(uint32_t, ent);
    v = (((d >> 12) & 1) + ((d >> 24) & 0x7f) * 2) << 5;
    p1[2] = (uint16_t)((((v ^ old2) & 0x1fe0) ^ old2));

    if (GAME_VAR(uint8_t, ent + 6) & 2) {
        return CALL_CDECL(0x57e490, p1, 0);
    }
    return CALL_CDECL(0x57e650, p1, 0);
}
