#include "../decomp.h"

/* draws a sprite/effect set for a slot: two body pieces then a conditional overlay, via the 0x10 sub-object's vtable */
GAME_FN(0x45ffa0, THISCALL, void, sub_45ffa0, (uint8_t *self, uint32_t *dev, uint32_t flag, int32_t x, int32_t t, int32_t alpha)) {
    uint32_t key;
    int32_t rem;
    uint32_t sel;
    uint32_t tmp;
    uint8_t *sub = self + 0x10;
    uint32_t *obj60 = FIELD(uint32_t *, self, 0x60);
    uint32_t *obj10 = (uint32_t *)sub;
    uint32_t arr;

    if (FIELD(int32_t, self, 0xd8) < 0) {
        key = 0xffffffff;
    } else {
        key = FIELD(uint32_t, self, 0xd8) ^ GAME_VAR(uint32_t, 0x5f3288);
    }

    if (!(FIELD(int32_t, self, 0xa0) == 5 && FIELD(int32_t, self, 0xa8) < 0x80)) {
        rem = ((t + 600) / 2) % 6;
        if (flag != 0) sel = FIELD(uint32_t, self, 0xfc);
        else sel = FIELD(uint32_t, self, 0xf4);
        tmp = (uint32_t)rem + 0x21;
        CALL_THIS(*(uint32_t *)*(uint32_t *)obj60, obj60, (uint32_t)&tmp);
        CALL_THIS(((uint32_t *)*obj10)[2], obj10, tmp, 0xffffffff);
        FIELD(uint32_t, FIELD(uint8_t *, self, 0x38), tmp * 4) = 0;
        arr = FIELD(uint32_t, FIELD(uint8_t *, self, 0x70), tmp * 8 + 4);
        CALL_CDECL(0x4226c0, dev, arr, x, sel, 0x5a, 0x10000);

        if (flag != 0) sel = FIELD(uint32_t, self, 0xfc);
        else sel = FIELD(uint32_t, self, 0xf4);
        tmp = 0x26 - (uint32_t)rem;
        obj60 = FIELD(uint32_t *, self, 0x60);
        CALL_THIS(*(uint32_t *)*(uint32_t *)obj60, obj60, (uint32_t)&tmp);
        CALL_THIS(((uint32_t *)*obj10)[2], obj10, tmp, 0xffffffff);
        FIELD(uint32_t, FIELD(uint8_t *, self, 0x38), tmp * 4) = 0;
        arr = FIELD(uint32_t, FIELD(uint8_t *, self, 0x70), tmp * 8 + 4);
        CALL_CDECL(0x4226c0, dev, arr, (uint32_t)(x + 0x15e), sel, 0x5a, 0x10000);
    }

    if (alpha >= 0x100) {
        tmp = (uint32_t)(key == flag) + ((flag != 0 ? 0xffffffffu : 0u) & 2) + 0x1d;
        obj60 = FIELD(uint32_t *, self, 0x60);
        CALL_THIS(*(uint32_t *)*(uint32_t *)obj60, obj60, (uint32_t)&tmp);
        CALL_THIS(((uint32_t *)*obj10)[2], obj10, tmp, 0xffffffff);
        FIELD(uint32_t, FIELD(uint8_t *, self, 0x38), tmp * 4) = 0;
        arr = FIELD(uint32_t, FIELD(uint8_t *, self, 0x70), tmp * 8 + 4);
        CALL_THIS(((uint32_t *)*dev)[3], dev, arr, (uint32_t)(x + 0x32), (uint32_t)t, 0, 0, 0);
        return;
    }
    if (alpha >= 0) {
        tmp = (uint32_t)(key == flag) + ((flag != 0 ? 0xffffffffu : 0u) & 2) + 0x1d;
        obj60 = FIELD(uint32_t *, self, 0x60);
        CALL_THIS(*(uint32_t *)*(uint32_t *)obj60, obj60, (uint32_t)&tmp);
        CALL_THIS(((uint32_t *)*obj10)[2], obj10, tmp, 0xffffffff);
        FIELD(uint32_t, FIELD(uint8_t *, self, 0x38), tmp * 4) = 0;
        arr = FIELD(uint32_t, FIELD(uint8_t *, self, 0x70), tmp * 8 + 4);
        CALL_THIS(((uint32_t *)*dev)[6], dev, arr, (uint32_t)(x + 0x32), (uint32_t)t, (uint32_t)alpha, 0, 0, 0);
    }
}
