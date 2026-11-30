#include "../decomp.h"

/* per-state draw/update handler: updates counter at +0x9c and issues draw calls on the renderer object */
GAME_FN(0x460200, THISCALL, void, sub_460200, (uint32_t self, uint32_t *rd)) {
    uint32_t flag;
    int32_t v = FIELD(int32_t, self, 0xd8);
    if (v < 0) flag = 0xffffffff;
    else flag = (uint32_t)v ^ GAME_VAR(uint32_t, 0x5f3288);
    int32_t state = FIELD(int32_t, self, 0xa0);
    uint32_t sub = self + 0x10;
    uint32_t tmp;
    uint32_t obj = (uint32_t)rd;
    uint32_t *rv = (uint32_t *)*rd;

    if (state == 5) {
        int32_t ebp;
        FIELD(int32_t, self, 0x9c) = 400;
        int32_t a8 = FIELD(int32_t, self, 0xa8);
        if (a8 < 0x80) ebp = 0;
        else ebp = (GAME_VAR(int32_t, 0xa52ee8 + ((uint32_t)(a8 - 0x100) & 0x1ff) * 4) * FIELD(int32_t, self, 0xe4)) >> 16;
        CALL_THIS(0x45ffa0, self, obj, 0, FIELD(uint32_t, self, 0xec),
                  FIELD(int32_t, self, 0xf4) - FIELD(int32_t, self, 0xe4) + ebp, 0x100);
        int32_t clamp = 0xff;
        a8 = FIELD(int32_t, self, 0xa8);
        if (a8 <= 0xff) clamp = a8;
        tmp = 7;
        CALL_THIS(((uint32_t *)*(uint32_t *)FIELD(uint32_t, self, 0x60))[0], FIELD(uint32_t, self, 0x60), &tmp);
        CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, tmp, 0xffffffff);
        FIELD(uint32_t, FIELD(uint32_t, self, 0x38), tmp * 4) = 0;
        CALL_THIS(rv[6], obj, FIELD(uint32_t, FIELD(uint32_t, self, 0x70), tmp * 8 + 4),
                  FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8), clamp, 0, 0, 0);
        CALL_THIS(0x45ffa0, self, obj, 1, FIELD(uint32_t, self, 0xec),
                  FIELD(int32_t, self, 0x100) - ebp, 0x100);
        return;
    }
    if (state == 6) {
        FIELD(int32_t, self, 0x9c) += (int32_t)((flag == 1) - (flag == 0));
        CALL_THIS(0x45ffa0, self, obj, 0, FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf4), 0x100);
        tmp = 7;
        CALL_THIS(((uint32_t *)*(uint32_t *)FIELD(uint32_t, self, 0x60))[0], FIELD(uint32_t, self, 0x60), &tmp);
        CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, tmp, 0xffffffff);
        FIELD(uint32_t, FIELD(uint32_t, self, 0x38), tmp * 4) = 0;
        CALL_THIS(rv[3], obj, FIELD(uint32_t, FIELD(uint32_t, self, 0x70), tmp * 8 + 4),
                  FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8), 0, 0, 0);
        CALL_THIS(0x45ffa0, self, obj, 1, FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xfc), 0x100);
        return;
    }
    if (state != 7) return;

    {
        uint32_t zeroF = (flag == 0);
        uint32_t rect[4];
        int32_t clamp;
        FIELD(int32_t, self, 0x9c) += (int32_t)((flag == 1) - zeroF);
        int32_t a8 = FIELD(int32_t, self, 0xa8);
        int32_t d = a8 - 0x80;
        if (d < 0) clamp = 0;
        else if (d > 0x80) clamp = 0x80;
        else clamp = d;
        rect[0] = FIELD(uint32_t, self, 0xec);
        rect[1] = FIELD(uint32_t, self, 0xf4);
        rect[2] = FIELD(uint32_t, self, 0xf0);
        rect[3] = FIELD(uint32_t, self, 0x100);
        CALL_THIS(rv[0x44 / 4], obj, rect);
        if (FIELD(int32_t, self, 0xa0) >= 6) {
            tmp = 0x29;
            CALL_THIS(((uint32_t *)*(uint32_t *)FIELD(uint32_t, self, 0x60))[0], FIELD(uint32_t, self, 0x60), &tmp);
            CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, tmp, 0xffffffff);
            FIELD(uint32_t, FIELD(uint32_t, self, 0x38), tmp * 4) = 0;
            CALL_THIS(rv[3], obj, FIELD(uint32_t, FIELD(uint32_t, self, 0x70), tmp * 8 + 4),
                      0xc8, FIELD(uint32_t, self, 0xf8), 0, 0, 0);
            tmp = 0x2a;
            CALL_THIS(((uint32_t *)*(uint32_t *)FIELD(uint32_t, self, 0x60))[0], FIELD(uint32_t, self, 0x60), &tmp);
            CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, tmp, 0xffffffff);
            FIELD(uint32_t, FIELD(uint32_t, self, 0x38), tmp * 4) = 0;
            CALL_THIS(rv[3], obj, FIELD(uint32_t, FIELD(uint32_t, self, 0x70), tmp * 8 + 4),
                      0x226, FIELD(uint32_t, self, 0xf8), 0, 0, 0);
        }
        a8 = FIELD(int32_t, self, 0xa8);
        if (a8 < 0x80) {
            uint32_t e = (uint32_t)(0x80 - a8) << 1;
            tmp = 7;
            CALL_THIS(((uint32_t *)*(uint32_t *)FIELD(uint32_t, self, 0x60))[0], FIELD(uint32_t, self, 0x60), &tmp);
            CALL_THIS(((uint32_t *)*(uint32_t *)sub)[2], sub, tmp, 0xffffffff);
            FIELD(uint32_t, FIELD(uint32_t, self, 0x38), tmp * 4) = 0;
            CALL_THIS(rv[6], obj, FIELD(uint32_t, FIELD(uint32_t, self, 0x70), tmp * 8 + 4),
                      FIELD(uint32_t, self, 0xec), FIELD(uint32_t, self, 0xf8), e, 0, 0, 0);
        }
        uint32_t p = flag ? FIELD(uint32_t, self, 0xf4) : FIELD(uint32_t, self, 0xfc);
        CALL_THIS(0x45ffa0, self, obj, zeroF, FIELD(uint32_t, self, 0xec), p,
                  (uint32_t)(0x80 - FIELD(int32_t, self, 0xa8)) << 1);
        int32_t c = flag ? FIELD(int32_t, self, 0xfc) : FIELD(int32_t, self, 0xf4);
        int32_t h = FIELD(int32_t, self, 0xe4);
        h = (h - (h >> 31)) >> 1;
        int32_t t = (300 - h - c) * clamp;
        t = (t + ((t >> 31) & 0x7f)) >> 7;
        CALL_THIS(0x45ffa0, self, obj, flag, FIELD(uint32_t, self, 0xec), (uint32_t)(t + c), 0x100);
    }
}
