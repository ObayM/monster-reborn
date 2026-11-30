#include "../decomp.h"

#define G_A4 GAME_VAR(uint32_t, 0xa57804)

/* state machine step over the bitfield words at 0xa57804/0xa57808 */
GAME_FN(0x5b8910, CDECLCALL, uint32_t, sub_5b8910, (void)) {
    uint16_t mask = GAME_VAR(uint16_t, 0xa57806);
    uint32_t state;
    int esi;
    uint32_t *tbl = (uint32_t *)0x5dd980;

    if (mask == 0) {
        GAME_VAR(uint16_t, 0xa57804) &= 0xfffe;
        GAME_VAR(uint16_t, 0xa57808) &= 0xff00;
        CALL_CDECL(0x5bf4b0);
        return 0;
    }
    state = GAME_VAR(uint32_t, 0xa57808) & 0xff;
    if (state == 0) {
        uint32_t v;
        GAME_VAR(uint16_t, 0xa55040) &= 0xfffe;
        v = G_A4;
        GAME_VAR(uint16_t, 0xa57804) = (uint16_t)((((uint8_t)tbl[0] & 0xf) << 3) | (v & 0xff87));
        esi = 0;
        {
            uint32_t *p = tbl;
            int found = 0;
            do {
                if (((uint32_t)mask & (1u << (*p & 31))) != 0) { found = 1; break; }
                p++;
                esi++;
            } while ((uint32_t)p < 0x5dd9b4);
            if (found) {
                uint32_t c = G_A4;
                GAME_VAR(uint16_t, 0xa57804) = (uint16_t)((((uint8_t)tbl[esi] & 0xf) << 3) | (c & 0xff87));
            }
        }
        CALL_CDECL(0x5b88a0);
        if ((GAME_VAR(uint8_t, 0xa57804) & 0x78) == 0x60) {
            CALL_CDECL(0x5bf4b0);
        } else {
            CALL_CDECL(0x5bf490, (G_A4 >> 3) & 0xf);
        }
        {
            uint32_t c = GAME_VAR(uint32_t, 0xa57808);
            uint8_t b = GAME_VAR(uint8_t, 0xa57808);
            c = (c + 1) ^ b;
            GAME_VAR(uint16_t, 0xa57808) ^= (uint16_t)(c & 0xff);
        }
        return 0;
    }
    if (state != 1) {
        GAME_VAR(uint16_t, 0xa57804) &= 0xfffe;
        GAME_VAR(uint16_t, 0xa57808) &= 0xff00;
        return 0;
    }
    {
        uint16_t r = (uint16_t)CALL_CDECL(0x5beeb0);
        uint32_t f = GAME_VAR(uint32_t, 0xa54e54);
        if (r != 0 && (f & 0x100)) {
            f = (f & 0xfffffeff) | 0x400;
            GAME_VAR(uint32_t, 0xa54e54) = f;
        }
        if (f & 0x400) {
            uint32_t ebx = G_A4;
            uint32_t cur = (ebx >> 3) & 0xf;
            uint32_t *p = tbl;
            esi = 0;
            do {
                if (cur == *p) break;
                p++;
                esi++;
            } while ((uint32_t)p < 0x5dd9b4);
            esi++;
            if (esi < 0x1a) {
                do {
                    uint32_t m = GAME_VAR(uint16_t, 0xa57806);
                    int idx = esi % 13;
                    if (m & (1u << (tbl[idx] & 31))) {
                        GAME_VAR(uint16_t, 0xa57804) = (uint16_t)((((uint8_t)tbl[esi % 13] & 0xf) << 3) | (ebx & 0xff87));
                        ebx = G_A4;
                        break;
                    }
                    esi++;
                } while (esi < 0x1a);
            }
            if ((GAME_VAR(uint8_t, 0xa57804) & 0x78) == 0x60) {
                CALL_CDECL(0x5bf4b0);
            } else {
                CALL_CDECL(0x5bf490, (ebx >> 3) & 0xf);
            }
            CALL_CDECL(0x44ef40, 0);
        }
    }
    if (CALL_CDECL(0x5aa480) == 0) return 0;
    {
        uint16_t r2;
        uint32_t a, b, c;
        uint32_t *p1, *p2;
        uint32_t t, u;
        uint8_t bl, cl, dl;
        uint16_t ax;

        GAME_VAR(uint8_t, 0xa57804) |= 2;
        GAME_VAR(uint16_t, 0xa57808) &= 0xff;
        r2 = (uint16_t)CALL_CDECL(0x5beeb0);
        c = GAME_VAR(uint32_t, 0xa5504c);
        b = GAME_VAR(uint32_t, 0xa55048);
        GAME_VAR(uint16_t, 0xa57802) = r2;
        a = GAME_VAR(uint32_t, 0xa55044);
        p1 = (uint32_t *)CALL_CDECL(0x5700f0, a, b, c);
        c = GAME_VAR(uint32_t, 0xa5504c);
        b = GAME_VAR(uint32_t, 0xa55048);
        a = GAME_VAR(uint32_t, 0xa55044);
        p2 = (uint32_t *)CALL_CDECL(0x5700f0, a, b, c);
        t = (*p1 >> 24) & 0x7f;
        u = (*p2 >> 12) & 1;
        bl = GAME_VAR(uint8_t, 0xa5780c);
        {
            uint32_t e = u + t * 2;
            uint8_t x = (uint8_t)e ^ GAME_VAR(uint8_t, 0xa5780e);
            GAME_VAR(uint16_t, 0xa5780e) ^= (uint16_t)x;
        }
        cl = GAME_VAR(uint8_t, 0xa55048);
        dl = GAME_VAR(uint8_t, 0xa55044) & 1;
        cl = (uint8_t)(cl << 1);
        cl |= dl;
        ax = (uint16_t)((cl << 8) | GAME_VAR(uint8_t, 0xa5780a));
        cl = GAME_VAR(uint8_t, 0xa5504c) ^ bl;
        bl = GAME_VAR(uint8_t, 0xa57808);
        GAME_VAR(uint16_t, 0xa5780a) = ax;
        {
            uint32_t edx = GAME_VAR(uint32_t, 0xa57808);
            GAME_VAR(uint16_t, 0xa5780c) ^= (uint16_t)cl;
            edx = (edx + 1) ^ bl;
            GAME_VAR(uint16_t, 0xa57808) ^= (uint16_t)(edx & 0xff);
        }
        CALL_CDECL(0x44ef40, 1);
        CALL_CDECL(0x5bf4b0);
        return 1;
    }
}
