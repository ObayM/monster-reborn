#include "../decomp.h"

/* checks whether a card slot entry can be used, trying each candidate stored in the global table */
GAME_FN(0x57e490, CDECLCALL, uint32_t, sub_57e490_57e490, (uint16_t *p, uint32_t arg2)) {
    uint32_t r, id, g, i;
    uint16_t fl;

    if (((GAME_VAR(uint8_t, 0xa54e5c) ^ FIELD(uint8_t, p, 2)) & 1) == 0) {
        CALL_CDECL(0x45e240, 4);
    }
    id = p[0];
    if (id == 0) return 0;
    fl = (uint16_t)((p[1] & 0xdfff) | 0x1000);
    p[1] = fl;
    {
        uint32_t a = fl & 1;
        uint32_t b = (fl >> 1) & 0x1f;
        if ((GAME_VAR(uint8_t, 0xa55d7a + b * 0x90 + a * 0xd44) & 2) == 0) return 0;
    }
    r = CALL_CDECL(0x568030, id);
    if (r == 0) return 0;
    if (FIELD(uint8_t, p, 3) & 0x40) {
        r = CALL_CDECL(0x568310, id);
        if (r == 0) return 0;
    }
    r = CALL_CDECL(0x402690, (r & 0xffff0000u) | p[0]);
    if (r != 0) {
        if ((FIELD(uint8_t, p, 2) & 0x3e) >= 10) return 0;
    } else {
        if ((FIELD(uint8_t, p, 2) & 0x3e) < 10) return 0;
        if (CALL_CDECL(0x5709d0, 0, 0x520) != 0) {
            uint16_t f = p[1];
            uint16_t v = (uint16_t)(((f >> 14) & 1) ^ (f & 1));
            if (v == (uint16_t)(GAME_VAR(uint8_t, 0xa54e5c) & 1)) {
                CALL_CDECL(0x45e240, 0x14);
            }
        }
    }
    g = GAME_VAR(uint32_t, 0xa55c94);
    if ((g & 0x7f00) == 0) {
        if (CALL_CDECL(0x57e880, p, arg2) == 0) return 0;
        if (CALL_CDECL(0x57eac0, p, arg2) == 0) return 0;
        return 1;
    }
    i = 0;
    do {
        uint8_t al = (uint8_t)(GAME_VAR(uint8_t, 0xa55c96 + i) & 0x3f);
        uint32_t src = GAME_VAR(uint32_t, 0xa55ca8 + i * 4);
        p[1] = (uint16_t)(((uint32_t)al << 6) | (p[1] & 0xf03f));
        p[8] = (uint16_t)src;
        p[9] = (uint16_t)(GAME_VAR(uint32_t, 0xa55ca8 + i * 4) >> 16);
        if (CALL_CDECL(0x57e880, p, arg2) != 0) {
            if (CALL_CDECL(0x57eac0, p, arg2) != 0) return 1;
        }
        i++;
    } while ((int32_t)i < (int32_t)((GAME_VAR(uint32_t, 0xa55c94) >> 8) & 0x7f));
    return 0;
}
