#include "../decomp.h"

/* Blits 16-bit pixels from src surface to dst surface with colorkey, skipping equal pixels, blending via table at 0x62ee04 */
static void Blend16_4d5b10(uint16_t *d, uint16_t s, uint32_t p6) {
    uint32_t k = (p6 & 0xf0) << 12;
    uint16_t *tbl = (uint16_t *)0x62ee04;
    uint16_t a = tbl[(k ^ 0xf0000) + (uint32_t)*d];
    uint16_t b = tbl[(uint32_t)s + k];
    *d = (uint16_t)(a + b);
}

GAME_FN(0x4d5b10, CDECLCALL, uint32_t, Blit_Blend16_4d5b10, (uint32_t p1, uint8_t *p2, uint32_t p3, uint8_t *p4, uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9, uint32_t p10, uint32_t p11)) {
    int32_t b[32];
    uint16_t key = (uint16_t)p5;
    int32_t dpitch, spitch, width, height;
    uint8_t *sp, *dp;

    if (CALL_CDECL(0x547180, p4, p2, p7, p8, b, p9, p10, p11) != 0)
        return 1;

    dpitch = FIELD(int32_t, p4, 8);
    spitch = FIELD(int32_t, p2, 8);
    width = b[7] - b[5];
    height = b[8] - b[6];
    sp = (uint8_t *)(uintptr_t)((uint32_t)(b[2] * spitch + b[1] * 2) + FIELD(uint32_t, p2, 4));
    dp = (uint8_t *)(uintptr_t)((uint32_t)(b[6] * dpitch + b[5] * 2) + FIELD(uint32_t, p4, 4));

    if (*(uint8_t *)&b[0] != 0) {
        int32_t rem = width & 7;
        int32_t cnt = width >> 3;
        int32_t sadv = spitch + (b[1] - b[3] + rem) * 2;
        int32_t dadv = dpitch + (rem - width) * 2;
        int32_t h = height;
        if (h > 0) {
            do {
                int32_t c = cnt;
                if (c > 0) {
                    do {
                        uint16_t *s = (uint16_t *)sp;
                        uint16_t *d = (uint16_t *)dp;
                        int i;
                        for (i = 0; i < 8; i++) {
                            if (i == 6) {
                                if (s[6] != key)
                                    CALL_THIS(0x4d6030, d + 6, s + 6, p6);
                            } else {
                                uint16_t sv = s[i];
                                if (sv != key && d[i] != sv)
                                    Blend16_4d5b10(&d[i], sv, p6);
                            }
                        }
                        dp += 16;
                        sp += 16;
                        c--;
                    } while (c != 0);
                }
                if (rem > 0) {
                    uint8_t *q = sp;
                    int32_t r = rem;
                    uint32_t diff = (uint32_t)(uintptr_t)dp - (uint32_t)(uintptr_t)sp;
                    do {
                        if (*(uint16_t *)q != key)
                            CALL_THIS(0x4d6030, (uint32_t)(uintptr_t)q + diff, q, p6);
                        q += 2;
                        r--;
                    } while (r != 0);
                }
                dp += dadv;
                sp += sadv;
                h--;
            } while (h != 0);
        }
        return 0;
    } else {
        int32_t step2 = b[0x10] * 2;
        int32_t xinit = b[0xd];
        int32_t xinc = b[0xe];
        int32_t xdec = b[0xf];
        int32_t yinc = b[0x12];
        int32_t ydec = b[0x13];
        int32_t yacc = b[0x11];
        int32_t rowadv = spitch * b[0x14];
        int32_t h = height;
        if (h > 0) {
            do {
                uint8_t *rowbase;
                uint8_t *s;
                uint8_t *d;
                int32_t xacc;
                yacc += yinc;
                if (yacc >= 0) {
                    sp += spitch;
                    yacc -= ydec;
                }
                rowbase = sp;
                xacc = xinit;
                if (width > 0) {
                    int32_t c = width;
                    d = dp;
                    s = sp;
                    do {
                        uint16_t sv;
                        xacc += xinc;
                        if (xacc >= 0) {
                            s += 2;
                            xacc -= xdec;
                        }
                        sv = *(uint16_t *)s;
                        if (sv != key && *(uint16_t *)d != sv)
                            Blend16_4d5b10((uint16_t *)d, sv, p6);
                        s += step2;
                        d += 2;
                        c--;
                    } while (c != 0);
                }
                dp += dpitch;
                sp = rowbase + rowadv;
                h--;
            } while (h != 0);
        }
        return 0;
    }
}
