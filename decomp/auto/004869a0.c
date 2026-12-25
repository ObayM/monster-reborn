#include "../decomp.h"

/* per-frame state update for a stepped/scrolling UI control (vtable-driven) */
GAME_FN(0x4869a0, THISCALL, uint32_t, ScrollBar_Update, (void *self)) {
    int32_t *p = (int32_t *)self;
    uint32_t tmp1[4];
    uint32_t tmp2[4];
    int32_t v10, v14;
    uint32_t o, inner;
    uint8_t ok;

    if ((uint8_t)p[0xf] == 0) {
        return 0;
    }

    o = CALL_THIS(((uint32_t *)*(uint32_t *)p)[0x24 / 4], p, tmp1);
    inner = FIELD(uint32_t, o, 4);
    CALL_THIS(((uint32_t *)*(uint32_t *)inner)[1], inner, &v14, &v10);
    tmp1[0] = ADDR(SharedRef_MouseVtable);
    CALL(SharedRef_Unlink, tmp1);

    v14 = v14 - (p[6] + p[5]);
    v10 = v10 - (p[8] + p[7]);
    if ((uint8_t)p[0x14] != 0) {
        int32_t t = v14;
        v14 = v10;
        v10 = t;
    }

    CALL_THIS(((uint32_t *)*(uint32_t *)p)[0x30 / 4], p);
    p[10] = 0;
    o = CALL_THIS(((uint32_t *)*(uint32_t *)p)[0x24 / 4], p, tmp1);
    inner = FIELD(uint32_t, o, 4);
    ok = (uint8_t)CALL_THIS(((uint32_t *)*(uint32_t *)inner)[0xc / 4], inner);
    tmp1[0] = ADDR(SharedRef_MouseVtable);
    CALL(SharedRef_Unlink, tmp1);

    if (ok == 0) {
        p[0xb] = 0;
        p[0xc] = 0;
        p[0xd] = -1;
        return 0;
    }

    if (p[0xb] == 3) {
        int32_t a, c;
        p[9] = 3;
        a = v10 - (p[0x11] + p[0xd]);
        if (a <= 0) {
            p[0xc] = 0;
            p[0x15] = p[0x16];
            return 0;
        }
        c = p[0x13] - p[0x12];
        if (a >= c) {
            p[0xc] = c;
            p[0x15] = p[0x17];
            return 0;
        }
        {
            int32_t lo = p[0x16];
            int32_t span = p[0x17] - lo;
            p[0xc] = a;
            span = span * a;
            p[0x15] = (c / 2 + span) / c + lo;
        }
        return 0;
    }

    if (p[9] != 0) {
        o = CALL_THIS(((uint32_t *)*(uint32_t *)p)[0x24 / 4], p, tmp1);
        inner = FIELD(uint32_t, o, 4);
        ok = (uint8_t)CALL_THIS(((uint32_t *)*(uint32_t *)inner)[0x2c / 4], inner);
        tmp1[0] = ADDR(SharedRef_MouseVtable);
        CALL(SharedRef_Unlink, tmp1);
        if (ok != 0) {
            o = CALL_THIS(((uint32_t *)*(uint32_t *)p)[0x24 / 4], p, tmp2);
            inner = FIELD(uint32_t, o, 4);
            CALL_THIS(((uint32_t *)*(uint32_t *)inner)[0x18 / 4], inner);
            tmp2[0] = ADDR(SharedRef_MouseVtable);
            CALL(SharedRef_Unlink, tmp2);
            p[0xe] = 0;
            p[0xb] = p[9];
            if (p[9] == 3) {
                p[0xd] = v10 - p[0x11] - p[0xc];
            }
        }
    }

    {
        int32_t mode = p[9];
        int32_t cnt;
        if (p[0xb] != mode) {
            return 0;
        }
        cnt = p[0xe];
        if ((cnt & 0xf) == 0) {
            int32_t r;
            switch (mode) {
            case 1:
                if ((uint8_t)p[0xf] != 0) {
                    p[0x15] = p[0x15] + (p[0x15] < p[0x17] ? 1 : 0);
                }
                break;
            case -1:
                if ((uint8_t)p[0xf] != 0) {
                    p[0x15] = p[0x15] - (p[0x15] > p[0x16] ? 1 : 0);
                }
                break;
            case 2:
                if ((uint8_t)p[0xf] != 0) {
                    r = p[0x18] + p[0x15];
                    if (!(r < p[0x17])) r = p[0x17];
                    p[0x15] = r;
                }
                break;
            case -2:
                if ((uint8_t)p[0xf] != 0) {
                    r = p[0x15] - p[0x18];
                    if (!(r > p[0x16])) r = p[0x16];
                    p[0x15] = r;
                }
                break;
            default:
                break;
            }
        }
        p[10] = mode;
        p[0xe] = cnt + (cnt < 0x10 ? 1 : 0);
    }
    return 0;
}
