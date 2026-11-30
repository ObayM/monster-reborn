#include "../decomp.h"

/* state machine step on the object at 0xa5506a; state in the high byte */
GAME_FN(0x40d070, CDECLCALL, void, sub_40d070_40d070, (void)) {
    uint32_t esi = GAME_VAR(uint32_t, 0x5f300c);
    uint32_t ebp = GAME_VAR(uint32_t, 0xa5506c);
    uint32_t state = GAME_VAR(uint16_t, 0xa5506a) >> 8;
    uint32_t v, a, b, r;
    uint32_t loc1, loc2, loc3, loc4;

    if (state == 0) {
        if ((GAME_VAR(uint8_t, 0xa55070) & 0x3e) == 0x1c) {
            int32_t n = (int32_t)CALL_CDECL(0x44baa0);
            uint32_t bad;
            if (n > 0x3e8) {
                uint32_t e = GAME_VAR(uint32_t, 0xa55070);
                uint32_t aa = e & 1;
                uint32_t c = (e >> 6) & 0xff;
                uint32_t bv = GAME_VAR(uint8_t, 0xa55d6a + 3396 * aa);
                bad = (((bv ^ c) & 0xffff) != 0);
            } else {
                uint32_t e = GAME_VAR(uint32_t, 0xa55070) & 0xffff;
                uint32_t aa = e & 1;
                uint32_t bb = (e >> 1) & 0x1f;
                uint32_t p = CALL_CDECL(0x41cf60, aa, bb);
                uint32_t pv = *(uint32_t *)(p + 0x10);
                bad = (pv != GAME_VAR(uint32_t, 0xa5506c));
            }
            if (bad) {
                uint32_t e, cur;
                CALL_CDECL(0x44ef40, 7);
                e = GAME_VAR(uint32_t, 0xa55070) & 0xffff;
                cur = GAME_VAR(uint32_t, 0xa5506c);
                a = e & 1;
                b = (e >> 1) & 0x1f;
                r = CALL_CDECL(0x41cf60, a, b);
                CALL_THIS(0x43c730, r, cur);
                v = GAME_VAR(uint16_t, 0xa5506a);
                GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)(((v & 0xff00) + 0x100) ^ (v & 0xff));
                return;
            }
        }
        v = GAME_VAR(uint8_t, 0xa5506a);
        GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)(v | 0x1000);
        goto s10;
    } else if (state == 0x10) {
        goto s10;
    } else if (state == 0x11) {
        if ((uint8_t)CALL_THIS(0x41d0c0, esi) != 0) return;
        a = GAME_VAR(uint16_t, 0xa55072);
        b = (a >> 1) & 0x1f;
        {
            uint32_t flag = 0;
            if (b == 0xc) flag = ((GAME_VAR(uint32_t, 0xa55072) & 0x3fc0) == 0);
            else if (b == 0xd) flag = ((GAME_VAR(uint32_t, 0xa55072) & 0x3fc0) != 0);
            if (flag) {
                r = CALL_CDECL(0x41cf60, a & 1, b);
                *(uint32_t *)(r + 0xc) = 0x100;
            }
        }
        GAME_VAR(uint16_t, 0xa5506a) &= 0xfffe;
        return;
    } else {
        v = GAME_VAR(uint16_t, 0xa5506a);
        GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)(((v & 0xff00) + 0x100) ^ (v & 0xff));
        return;
    }

s10:
    if ((uint8_t)CALL_THIS(0x41d0c0, esi) != 0) return;
    a = GAME_VAR(uint16_t, 0xa55072);
    b = (a >> 1) & 0x1f;
    {
        uint32_t flag = 0;
        if (b == 0xc) flag = ((GAME_VAR(uint32_t, 0xa55072) & 0x3fc0) == 0);
        else if (b == 0xd) flag = ((GAME_VAR(uint32_t, 0xa55072) & 0x3fc0) != 0);
        if (flag) {
            r = CALL_CDECL(0x41cf60, a & 1, b);
            *(uint32_t *)(r + 0xc) = 0x810;
        }
    }
    {
        uint32_t e = GAME_VAR(uint32_t, 0xa55070);
        uint32_t lo = e & 0xffff;
        uint32_t f = (lo >> 1) & 0x1f;
        if ((int32_t)f < 0xc || (int32_t)f > 0xf) {
            uint32_t res = CALL_CDECL(0x41cee0, lo & 1, f, (lo >> 6) & 0xff);
            if (res == 0) {
                GAME_VAR(uint16_t, 0xa5506a) &= 0xfffe;
                return;
            }
        } else {
            loc1 = lo;
            CALL_THIS(0x41d160, esi, GAME_VAR(uint32_t, 0xa5506c), (uint32_t)&loc1);
        }
    }
    {
        uint16_t t;
        t = (uint16_t)CALL_CDECL(0x4022e0, ebp);
        if (t >= 0x780) {
            t = (uint16_t)CALL_CDECL(0x4022e0, ebp);
            if (t <= 0x783) {
                uint32_t g = (GAME_VAR(uint8_t, 0xa55072) >> 1) & 0x1f;
                if ((int32_t)g >= 0xc && (int32_t)g <= 0xf) {
                    loc2 = GAME_VAR(uint32_t, 0xa55070) & 0xffff;
                    CALL_THIS(0x41d3f0, esi, (uint32_t)&loc2);
                    return;
                }
            }
        }
    }
    CALL_CDECL(0x44ef40, 7);
    loc3 = GAME_VAR(uint16_t, 0xa55072);
    loc4 = GAME_VAR(uint32_t, 0xa55070) & 0xffff;
    CALL_THIS(0x41d6c0, esi, (uint32_t)&loc4, (uint32_t)&loc3);
    v = GAME_VAR(uint16_t, 0xa5506a);
    GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)(((v & 0xff00) + 0x100) ^ (v & 0xff));
}
