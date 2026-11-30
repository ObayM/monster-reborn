#include "../decomp.h"

/* tries to validate/place a card entry (id word + flags word), iterating candidate slots from globals */
GAME_FN(0x57e650, CDECLCALL, uint32_t, sub_57e650, (uint16_t *p, uint32_t arg2)) {
    uint32_t r;
    if (p[0] == 0) return 0;
    if ((((uint8_t)p[1] ^ GAME_VAR(uint8_t, 0xa54e5c)) & 1) == 0) {
        CALL_CDECL(0x45e240, 4);
    }
    p[1] = p[1] & 0xcfff;
    if (p[1] & 0x4000) return 0;
    if ((p[1] & 0x3e) == 0x16) {
        if (CALL_CDECL(0x402690, (uint32_t)p[0]) != 0) {
            if (CALL_CDECL(0x5682d0, (uint32_t)p[0]) == 0) return 0;
        } else {
            if (CALL_CDECL(0x56a430, (uint32_t)(p[1] & 1), (uint32_t)p[0]) == 0) return 0;
            if ((((uint8_t)p[1] ^ GAME_VAR(uint8_t, 0xa577fa)) & 1) != 0) return 0;
            if ((uint16_t)CALL_CDECL(0x4025d0, (uint32_t)p[0]) != 0x16) return 0;
            if (CALL_CDECL(0x5699c0, 0x49c) != 0) return 0;
        }
    } else {
        uint32_t v, idx, side, w;
        if (CALL_CDECL(0x402690, (uint32_t)p[0]) != 0) return 0;
        v = p[1];
        if ((v & 0x3e) < 10) return 0;
        idx = (v >> 1) & 0x1f;
        side = v & 1;
        w = GAME_VAR(uint16_t, 0xa55d7a + idx * 0x90 + side * 0xd44);
        if (w & 2) return 0;
        if (!(w & 0x400)) return 0;
    }
    if (CALL_CDECL(0x402690, (uint32_t)p[0]) == 0) {
        if (CALL_CDECL(0x5709d0, 0, 0x520) != 0) {
            uint32_t t = p[1];
            uint16_t a = (uint16_t)(((t >> 14) & 1) ^ (t & 1));
            uint16_t b = (uint16_t)(GAME_VAR(uint8_t, 0xa54e5c) & 1);
            if (a == b) CALL_CDECL(0x45e240, 0x14);
        }
    }
    if ((GAME_VAR(uint32_t, 0xa55c94) & 0x7f00) == 0) {
        r = CALL_CDECL(0x57e880, (uint32_t)p, arg2);
        if (r == 0) return 0;
        r = CALL_CDECL(0x57eac0, (uint32_t)p, arg2);
        if (r == 0) return 0;
        return 1;
    } else {
        int32_t i = 0;
        uint32_t src = 0xa55ca8;
        for (;;) {
            uint32_t d;
            uint32_t al = GAME_VAR(uint8_t, 0xa55c96 + i) & 0x3f;
            p[1] = (uint16_t)((al << 6) | (p[1] & 0xf03f));
            p[8] = GAME_VAR(uint16_t, src);
            d = GAME_VAR(uint32_t, src);
            p[9] = (uint16_t)(d >> 16);
            if (CALL_CDECL(0x57e880, (uint32_t)p, arg2) != 0) {
                if (CALL_CDECL(0x57eac0, (uint32_t)p, arg2) != 0) return 1;
            }
            i++;
            src += 4;
            if (!(i < (int32_t)((GAME_VAR(uint32_t, 0xa55c94) >> 8) & 0x7f))) break;
        }
    }
    return 0;
}
