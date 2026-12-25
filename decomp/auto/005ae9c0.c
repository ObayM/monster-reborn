#include "../decomp.h"

/* AI helper: picks a (slot<<8 | side) target among 5 slots per side, trying several priority rules in order */
GAME_FN(0x5ae9c0, CDECLCALL, uint32_t, sub_5ae9c0, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t me = param_1;
    uint32_t i;
    uint32_t buf[3];
    uint32_t base, p;

    for (i = 0; (int32_t)i < 5; i++) {
        if (CALL(sub_5aecb0, me, 1 - me, i, param_3) != 0) {
            uint32_t v = ((i & 0xff) << 8) | ((1 - me) & 0xff);
            if (param_2 != v) {
                return v;
            }
        }
    }

    base = Place_Card + (me & 1) * 0x351 * 4;

    p = base;
    for (i = 0; (int32_t)i < 5; i++, p += 0x90) {
        if ((FIELD(uint16_t, p, 0) & 0xfff) != 0 &&
            param_2 != (((i & 0xff) << 8) | (me & 0xff)) &&
            CALL(Place_HasMark, me, i, 0x403) != 0 &&
            CALL(sub_5aecb0, me, me, i, param_3) != 0) {
            return ((i & 0xff) << 8) | (me & 0xff);
        }
    }

    p = base;
    for (i = 0; (int32_t)i < 5; i++, p += 0x90) {
        uint32_t v = FIELD(uint16_t, p, 0) & 0xfff;
        if ((uint16_t)v != 0 &&
            param_2 != (((i & 0xff) << 8) | (me & 0xff)) &&
            ((FIELD(uint32_t, p, 0) >> 12) & 1) == me) {
            uint32_t id = CALL(Card_Kind, v) & 0xffff;
            if ((id == 0x2f || id == 0x23d) &&
                CALL(sub_5aecb0, me, me, i, param_3) != 0) {
                return ((i & 0xff) << 8) | (me & 0xff);
            }
        }
    }

    p = base;
    for (i = 0; (int32_t)i < 5; i++, p += 0x90) {
        if ((FIELD(uint16_t, p, 0) & 0xfff) != 0 &&
            param_2 != (((i & 0xff) << 8) | (me & 0xff))) {
            if (CALL(Place_CountAttached, me, i, 0x60c) != 0 ||
                CALL(Place_CountAttached, me, i, 0x2df) != 0 ||
                CALL(Place_CountAttached, me, i, 0x58b) != 0 ||
                CALL(Place_CountAttached, me, i, 0x4dc) != 0 ||
                CALL(Place_CountAttached, me, i, 0x15c) != 0) {
                return ((i & 0xff) << 8) | (me & 0xff);
            }
        }
    }

    if (param_3 != 0) {
        return 0xffffffff;
    }
    param_3 = 0x514;
    param_1 = 0xffffffff;
    p = base;
    for (i = 0; (int32_t)i < 5; i++, p += 0x90) {
        uint32_t v = FIELD(uint16_t, p, 0) & 0xfff;
        if ((uint16_t)v != 0) {
            uint32_t key = (((i & 0xff) << 8) & 0xffff) | (me & 0xff);
            if (key != param_2 &&
                CALL(sub_5aecb0, me, me, i, 0) != 0 &&
                (uint16_t)CALL(Card_Frame, v) == 0) {
                int32_t a, b, m;
                CALL(Monster_CalcStats, me, i, buf);
                a = (int32_t)buf[1];
                b = (int32_t)buf[2];
                m = (a > b) ? a : b;
                if ((uint32_t)m <= param_3) {
                    param_1 = key;
                    param_3 = (uint32_t)m;
                }
            }
        }
    }
    return param_1;
}
