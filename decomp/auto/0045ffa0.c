#include "../decomp.h"

/* draws the two body sprites for a slot, then a conditional overlay via the 0x10 sub-object's vtable */
GAME_FN(0x45ffa0, THISCALL, void, sub_45ffa0, (uint8_t *self, uint32_t *dev, uint32_t flag, int32_t x, int32_t t, int32_t alpha)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *app = (uint32_t *)(self + 0x10);
    uint32_t *obj60;
    uint32_t key;
    uint32_t rem;
    uint32_t sel;
    uint32_t tmp;
    uint32_t y;
    uint32_t arr;

    if (FIELD(int32_t, self, 0xd8) < 0) {
        key = 0xffffffffu;
    } else {
        key = FIELD(uint32_t, self, 0xd8) ^ GAME_VAR(uint32_t, 0x5f3288);
    }
    FIELD(uint32_t, frame, 0x10) = key;

    if (!(FIELD(int32_t, self, 0xa0) == 5 && FIELD(int32_t, self, 0xa8) < 0x80)) {
        rem = (uint32_t)(((t + 600) / 2) % 6);
        FIELD(uint32_t, frame, 0x14) = rem;

        if (flag != 0) sel = FIELD(uint32_t, self, 0xfc);
        else sel = FIELD(uint32_t, self, 0xf4);
        FIELD(uint32_t, frame, 0x1c) = sel;

        tmp = rem + 0x21u;
        FIELD(uint32_t, frame, 0x20) = tmp;
        obj60 = FIELD(uint32_t *, self, 0x60);
        CALL_THIS(*(uint32_t *)*(uint32_t *)obj60, obj60, (uint32_t)(frame + 0x20));

        tmp = FIELD(uint32_t, frame, 0x20);
        CALL_THIS(((uint32_t *)*app)[2], app, tmp, 0xffffffff);

        tmp = FIELD(uint32_t, frame, 0x20);
        FIELD(uint32_t, FIELD(uint8_t *, self, 0x38), tmp * 4) = 0;
        y = FIELD(uint32_t, frame, 0x1c);
        arr = FIELD(uint32_t, FIELD(uint8_t *, self, 0x70), tmp * 8 + 4);
        CALL(Sprite_DrawRotated, (uint32_t)dev, arr, (uint32_t)x, y, 0x5a, 0x10000);

        if (flag != 0) sel = FIELD(uint32_t, self, 0xfc);
        else sel = FIELD(uint32_t, self, 0xf4);
        FIELD(uint32_t, frame, 0x1c) = sel;

        rem = FIELD(uint32_t, frame, 0x14);
        tmp = 0x26u - rem;
        FIELD(uint32_t, frame, 0x20) = tmp;
        obj60 = FIELD(uint32_t *, self, 0x60);
        CALL_THIS(*(uint32_t *)*(uint32_t *)obj60, obj60, (uint32_t)(frame + 0x20));

        tmp = FIELD(uint32_t, frame, 0x20);
        CALL_THIS(((uint32_t *)*app)[2], app, tmp, 0xffffffff);

        tmp = FIELD(uint32_t, frame, 0x20);
        FIELD(uint32_t, FIELD(uint8_t *, self, 0x38), tmp * 4) = 0;
        y = FIELD(uint32_t, frame, 0x1c);
        arr = FIELD(uint32_t, FIELD(uint8_t *, self, 0x70), tmp * 8 + 4);
        CALL(Sprite_DrawRotated, (uint32_t)dev, arr, (uint32_t)(x + 0x15e), y, 0x5a, 0x10000);
    }

    if (alpha >= 0x100) {
        uint32_t keyv = FIELD(uint32_t, frame, 0x10);
        tmp = (uint32_t)(keyv == flag) + (flag != 0 ? 2u : 0u) + 0x1du;
        FIELD(uint32_t, frame, 0x2c) = tmp;

        obj60 = FIELD(uint32_t *, self, 0x60);
        CALL_THIS(*(uint32_t *)*(uint32_t *)obj60, obj60, (uint32_t)(frame + 0x2c));

        tmp = FIELD(uint32_t, frame, 0x2c);
        CALL_THIS(((uint32_t *)*app)[2], app, tmp, 0xffffffff);

        tmp = FIELD(uint32_t, frame, 0x2c);
        FIELD(uint32_t, FIELD(uint8_t *, self, 0x38), tmp * 4) = 0;
        arr = FIELD(uint32_t, FIELD(uint8_t *, self, 0x70), tmp * 8 + 4);
        CALL_THIS(((uint32_t *)*dev)[3], dev, arr, (uint32_t)(x + 0x32), (uint32_t)t, 0, 0, 0);
        return;
    }

    if (alpha >= 0) {
        uint32_t keyv = FIELD(uint32_t, frame, 0x10);
        tmp = (uint32_t)(keyv == flag) + (flag != 0 ? 2u : 0u) + 0x1du;
        FIELD(uint32_t, frame, 0x20) = tmp;

        obj60 = FIELD(uint32_t *, self, 0x60);
        CALL_THIS(*(uint32_t *)*(uint32_t *)obj60, obj60, (uint32_t)(frame + 0x20));

        tmp = FIELD(uint32_t, frame, 0x20);
        CALL_THIS(((uint32_t *)*app)[2], app, tmp, 0xffffffff);

        tmp = FIELD(uint32_t, frame, 0x20);
        FIELD(uint32_t, FIELD(uint8_t *, self, 0x38), tmp * 4) = 0;
        arr = FIELD(uint32_t, FIELD(uint8_t *, self, 0x70), tmp * 8 + 4);
        CALL_THIS(((uint32_t *)*dev)[6], dev, arr, (uint32_t)(x + 0x32), (uint32_t)t, (uint32_t)alpha, 0, 0, 0);
    }
}
