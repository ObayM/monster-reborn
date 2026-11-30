#include "../decomp.h"

/* UI helper: computes a position from a selector (2/3, 8, 4) and calls 0x47fc80 on the object in global 0x5f33e4 */
GAME_FN(0x488d10, THISCALL, uint32_t, sub_488d10_488d10, (uint8_t *self, int32_t p2, int32_t p3)) {
    int32_t local;
    int32_t a, b, v, w;
    uint32_t obj;
    uint32_t ret = (uint32_t)p2;

    if (p2 == 2 || p2 == 3) {
        int32_t idx = (p2 != 2) ? 14 : 7;
        v = FIELD(int32_t, FIELD(uint8_t *, self, 0x2c), 0xc + idx * 8);
        obj = CALL_THIS(0x417f40, self + 0x24, idx + 1);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t *, obj, 0), 0x38), obj, &local, &p2);
        p2 = p2 / 5;
        return CALL_THIS(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), 400, (uint32_t)((p3 + 1) * p2 + v % 1000 - 1));
    }
    if (p2 == 8) {
        if (p3 >= 2) {
            v = FIELD(int32_t, FIELD(uint8_t *, self, 0xb8), 4 + (p3 - 1) * 8);
            obj = CALL_THIS(0x417f40, self + 0xb0, p3 - 1);
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t *, obj, 0), 0x38), obj, &p3, &p2);
            a = v / 1000 + p3 / 2;
            b = v % 1000 + p2 / 2;
            return CALL_THIS(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), (uint32_t)a, (uint32_t)b);
        } else {
            uint8_t *tbl = FIELD(uint8_t *, self, 0xb8);
            int32_t base = GAME_VAR(int32_t, 0x5dbda0);
            v = FIELD(int32_t, tbl, base * 8 + 0x14);
            w = FIELD(int32_t, tbl, (p3 + base) * 8 + 4);
            a = w / 1000 + (v / 1000) / 2;
            b = (v % 1000) / 2 + w % 1000;
            return CALL_THIS(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), (uint32_t)a, (uint32_t)b);
        }
    }
    if (p2 == 4) {
        uint8_t *t;
        uint32_t o;
        if (p3 < 0) return (uint32_t)p3;
        t = FIELD(uint8_t *, self, 0x2c);
        p3 = p3 + 0x23;
        v = FIELD(int32_t, t, p3 * 8 + 4) + FIELD(int32_t, t, 0x114);
        o = FIELD(uint32_t, self, 0x74);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t *, o, 0), 0), o, &p3);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t *, self + 0x24, 0), 8), self + 0x24, (uint32_t)p3, 0xffffffffu);
        FIELD(uint32_t, FIELD(uint8_t *, self, 0x4c), p3 * 4) = 0;
        o = FIELD(uint32_t, FIELD(uint8_t *, self, 0x84), p3 * 8 + 4);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t *, o, 0), 0x38), o, &p2, &local);
        a = v / 1000 + p2 / 2;
        b = v % 1000 + local / 2;
        return CALL_THIS(0x47fc80, GAME_VAR(uint32_t, 0x5f33e4), (uint32_t)a, (uint32_t)b);
    }
    return ret;
}
