#include "../decomp.h"

/* Per-step handler for a packet state machine; advances the state field at 0xa5508e. */
static void st_inc_5ac310(void) {
    uint16_t s = GAME_VAR(uint16_t, 0xa5508e);
    uint16_t d = (uint16_t)(((s & 0xffe0) + 0x20) ^ s) & 0xfe0;
    GAME_VAR(uint16_t, 0xa5508e) = (uint16_t)(s ^ d);
}

static void st_reset_5ac310(void) {
    uint16_t s = GAME_VAR(uint16_t, 0xa5508e);
    GAME_VAR(uint16_t, 0xa5508e) = (uint16_t)((s & 0xf11f) | 0x100);
}

GAME_FN(0x5ac310, CDECLCALL, uint32_t, sub_5ac310, (uint32_t param_1)) {
    uint32_t x = GAME_VAR(uint32_t, 0xa55080);
    uint32_t a = (uint8_t)((((x >> 1) & 0xf) << 1) | (x & 1));
    uint16_t V = (uint16_t)(a << 8);
    uint32_t bl = V & 0xff;
    uint32_t b, c, t;

    b = (V >> 8) & 1; c = (V >> 9) & 0xf;
    t = GAME_VAR(uint32_t, 0xa55d74 + 0xd44 * b + 0x90 * c);
    V = (uint16_t)(V ^ (((((t >> 12) & 1) + ((t >> 24) & 0x7f) * 2) ^ bl) & 0xff));

    b = (V >> 8) & 1; c = (V >> 9) & 0xf;
    V = (uint16_t)((V & 0xbfff) | (((GAME_VAR(uint8_t, 0xa55d7a + 0xd44 * b + 0x90 * c)) & 2) << 13));

    b = (V >> 8) & 1; c = (V >> 9) & 0xf;
    V = (uint16_t)((V & 0xdfff) | (((GAME_VAR(uint8_t, 0xa55d7a + 0xd44 * b + 0x90 * c)) & 1) << 13));
    uint32_t uVar5 = V;

    uint32_t sw = (GAME_VAR(uint16_t, 0xa5508e) >> 5) & 0x7f;
    if (sw - 3 > 4) return 1;
    bl = GAME_VAR(uint8_t, 0xa577fa);

    if (sw == 3) {
        if (GAME_VAR(uint16_t, 0xa55c80) > 1) {
            st_reset_5ac310();
            return 0;
        }
        b = (uVar5 >> 8) & 1; c = (uVar5 >> 9) & 0xf;
        t = GAME_VAR(uint32_t, 0xa55d74 + 0xd44 * b + 0x90 * c);
        if ((t & 0xfff) == 0) return 1;
        GAME_VAR(uint16_t, 0xa55c94) &= 0x80ff;
        GAME_VAR(uint16_t, 0xa55090) = (uint16_t)((GAME_VAR(uint32_t, 0xa55090) & 0x8000) | (bl & 1));
        GAME_VAR(uint16_t, 0xa57822) = 0;
        st_inc_5ac310();
    } else if (sw == 5) {
        if (GAME_VAR(uint16_t, 0xa57822) == 0) {
            uint32_t e = GAME_VAR(uint32_t, 0xa55090);
            uint32_t d = ((((e & 0xff80) + 0x80) ^ e) & 0x7f80);
            GAME_VAR(uint16_t, 0xa55090) ^= (uint16_t)d;
            uint16_t s = GAME_VAR(uint16_t, 0xa5508e);
            uint16_t f = (uint16_t)(((s & 0xffe0) - 1) ^ s) & 0xfe0;
            GAME_VAR(uint16_t, 0xa5508e) = (uint16_t)(s ^ f);
            return 0;
        }
        st_inc_5ac310();
        return 0;
    } else if (sw == 6) {
        uint32_t cur = GAME_VAR(uint32_t, 0xa55090) & 0xffff;
        uint32_t u8 = cur & 0x7f;
        uint32_t w = GAME_VAR(uint16_t, 0x5dd0a4 + ((cur >> 7) & 0xff) * 2);
        uint32_t u3 = CALL_CDECL(0x56a9e0, u8, w);
        uint32_t a1 = (u8 != 0 ? 0x8000u : 0u) | 0x91;
        CALL_CDECL(0x5b9170, a1, u3, 0, 0);
        uint32_t tt = GAME_VAR(uint32_t, 0xa55d74 + 0x90 * u3 + 0xd44 * (u8 & 1));
        uint32_t a2 = ((tt >> 12) & 1) + ((tt >> 24) & 0x7f) * 2;
        uint32_t a0 = ((((u8 << 6) | (param_1 & 0x3f)) << 9 | (u3 & 0x1f)) << 16) | (tt & 0xfff);
        CALL_CDECL(0x5ba490, a0, a2, uVar5 & 0xffff);
        st_inc_5ac310();
        return 0;
    } else if (sw == 7) {
        if (CALL_CDECL(0x5bbe40) == 0) {
            st_reset_5ac310();
        }
        return 0;
    }
    /* cases 3 (continuing) and 4 */
    {
        uint32_t esi = GAME_VAR(uint32_t, 0xa55090);
        if ((esi & 0x7f80) < 0x100) {
            do {
                uint32_t cur = GAME_VAR(uint32_t, 0xa55090);
                uint32_t u3 = cur & 0x7f;
                uint32_t u1 = GAME_VAR(uint16_t, 0x5dd0a4 + (((cur & 0xffff) >> 7) & 0xff) * 2);
                if (CALL_CDECL(0x56aa50, u3, u1) != 0) {
                    uint16_t wv[10];
                    wv[0] = (uint16_t)CALL_CDECL(0x402460, u1);
                    wv[1] = 0; wv[2] = 0; wv[3] = 0; wv[4] = 0;
                    wv[5] = 0; wv[6] = 0; wv[7] = 0; wv[8] = 0; wv[9] = 0;
                    wv[1] = (uint16_t)(wv[1] ^ (u3 & 1));
                    uint32_t u8 = CALL_CDECL(0x56a9e0, u3, u1);
                    wv[1] = (uint16_t)(((((param_1 & 0x3f) << 5) | (u8 & 0x1f)) << 1) | (wv[1] & 0xf001));
                    uint32_t idx = (wv[1] >> 1) & 0x1f;
                    wv[8] = (uint16_t)uVar5;
                    uint32_t tt = GAME_VAR(uint32_t, 0xa55d74 + 0x90 * idx + 0xd44 * (u3 & 1));
                    uint32_t v = ((((tt >> 12) & 1) + ((tt >> 24) & 0x7f) * 2) << 5);
                    wv[2] = (uint16_t)(wv[2] ^ ((v ^ wv[2]) & 0x1fe0));
                    if (CALL_CDECL(0x57e650, (uint32_t)(uintptr_t)wv, 0) != 0) {
                        CALL_CDECL(0x5bcf40, u3, u1);
                        st_inc_5ac310();
                        return 0;
                    }
                }
                uint32_t e = GAME_VAR(uint32_t, 0xa55090);
                GAME_VAR(uint16_t, 0xa55090) ^= (uint16_t)((((e & 0xff80) + 0x80) ^ e) & 0x7f80);
                esi = GAME_VAR(uint32_t, 0xa55090);
            } while ((esi & 0x7f80) < 0x100);
        }
        bl = GAME_VAR(uint8_t, 0xa577fa);
        uint32_t cur = GAME_VAR(uint32_t, 0xa55090);
        uint32_t low7 = cur & 0x7f;
        uint32_t tv = ((1 - low7) ^ (cur & 0xff)) & 0x7f;
        uint32_t nv = (tv ^ cur) & 0x807f;
        GAME_VAR(uint16_t, 0xa55090) = (uint16_t)nv;
        if ((((bl & 1) ^ (nv & 0xff)) & 0x7f) != 0) return 0;
        st_reset_5ac310();
        return 0;
    }
}
