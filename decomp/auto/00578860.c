#include "../decomp.h"

/* run an action over a duelist's cards for side p (card scan with effect dispatch) */
GAME_FN(0x578860, CDECLCALL, void, sub_578860_578860, (uint32_t p, int32_t count, int32_t flag)) {
    uint32_t cnt = GAME_VAR(uint8_t, 0xa55d68 + (p & 1) * 3396);
    uint32_t pk = ((uint32_t)(uint8_t)(1 - (uint8_t)p) << 16) | (p & 0xff);
    uint32_t iv = CALL_CDECL(0x5709d0, p, 0x294);
    int bv = 0;
    if (count == 0) return;
    if (iv != 0) {
        uint32_t t = CALL_CDECL(0x402460, 0x294);
        CALL_CDECL(0x578400, 1 - p, t);
    }
    if (count > 0) {
        uint32_t *cp = (uint32_t *)(0xa56574 + (p & 1) * 3396);
        uint32_t hi = (p != 0) ? 0x8000 : 0;
        do {
            int skip_inc = 0;
            uint32_t v;
            CALL_CDECL(0x5b9170, hi | 0x61, 1, 1, 0);
            v = *cp;
            if ((uint16_t)CALL_CDECL(0x4022e0, v & 0xfff) == 0x2fa &&
                CALL_CDECL(0x570be0, p, cp) != 0) {
                uint32_t w = *cp;
                uint32_t r = CALL_CDECL(0x5ba490,
                                        (w & 0xfff) | (p << 31) | 0x365f0000,
                                        ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2,
                                        pk);
                if (r == 0) {
                    uint32_t e = CALL_CDECL(0x570be0, p, cp);
                    CALL_CDECL(0x574960, p, 0xb, e - 1);
                }
            } else {
                if (flag == 0 && iv == 0) {
                    /* fallthrough to increment */
                } else {
                    uint32_t id = *cp & 0xfff;
                    uint32_t g;
                    CALL_CDECL(0x578430, p, id);
                    g = CALL_CDECL(0x4022e0, id, cnt, 0);
                    CALL_CDECL(0x5b9170, hi | 0x1f, g, cnt, 0);
                    if (iv != 0 && CALL_CDECL(0x402690, id) != 0 &&
                        (uint16_t)CALL_CDECL(0x4027b0, id) >= 0x5dc) {
                        CALL_CDECL(0x579310, p, cnt, cp, 1);
                        skip_inc = 1;
                    } else if (flag != 0 && (uint16_t)CALL_CDECL(0x4025d0, id) == 0x16) {
                        CALL_CDECL(0x5759a0, p, cnt, cp, 1);
                        bv = 1;
                        skip_inc = 1;
                    }
                }
            }
            if (!skip_inc) cnt++;
            cp++;
            count--;
        } while (count != 0);
    }
    {
        uint32_t i = 5;
        uint32_t *sp = (uint32_t *)(0xa56044 + ((0xffffffffu - p) & 1) * 3396);
        do {
            if ((uint16_t)CALL_CDECL(0x4022e0, *sp & 0xfff) == 0x475) {
                uint32_t v = sp[0x23];
                uint32_t b6 = *(uint8_t *)((uint32_t)sp + 6);
                if (((b6 >> 1) & ~(v >> 5) & ~(v >> 1) & 1) != 0) {
                    uint32_t w = *sp;
                    uint32_t a0 = (((i & 0x1f) | 0x3620) << 16) |
                                  ((((uint32_t)0 - (p + 1)) << 31) & 0xb6200000u) |
                                  (w & 0xfff);
                    CALL_CDECL(0x5ba490, a0,
                               ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2,
                               pk);
                }
            }
            i++;
            sp += 0x24;
        } while ((int32_t)i < 10);
    }
    CALL_CDECL(0x579810);
    CALL_CDECL(0x59d560, p);
    if (!bv) {
        CALL_CDECL(0x598590, GAME_VAR(uint8_t, 0xa577fa) & 1, 0x1b, pk);
    }
    CALL_CDECL(0x579890);
}
