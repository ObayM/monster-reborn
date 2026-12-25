#include "../decomp.h"

/* per-event handler: updates scroll/selection index at +0x144 and notifies the sub-object at +0xf0 */
GAME_FN(0x4714e0, THISCALL, uint32_t, ListScreen_HandleWheel, (uint32_t self)) {
    int32_t x = 0, a = 0, b = 0, c = 0, d = 0;
    uint32_t obj, fn;
    int32_t base_x, base_y, right, bottom, r;
    uint32_t sub;

    obj = FIELD(uint32_t, self, 0x60);
    fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0);
    CALL_THIS(fn, obj, (uint32_t)&x);

    obj = self + 0x10;
    fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 8);
    CALL_THIS(fn, obj, (uint32_t)x, 0xffffffffu);

    FIELD(int32_t, FIELD(uint32_t, self, 0x38), x * 4) = 0;

    obj = FIELD(uint32_t, FIELD(uint32_t, self, 0x70), x * 8 + 4);
    fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x38);
    CALL_THIS(fn, obj, (uint32_t)&a, (uint32_t)&b);

    base_y = FIELD(int32_t, self, 0x270);
    base_x = FIELD(int32_t, self, 0x26c);
    bottom = b + base_y;
    right = base_x + a;

    obj = FIELD(uint32_t, self, 0x9c);
    fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 4);
    CALL_THIS(fn, obj, (uint32_t)&c, (uint32_t)&d);

    if (c > base_x && c < right && d > base_y && d < bottom) {
        obj = FIELD(uint32_t, self, 0x9c);
        fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x44);
        r = (int32_t)CALL_THIS(fn, obj);
        if (r > 0) {
            if (FIELD(uint8_t, self, 0x12c) != 0) {
                int32_t v = FIELD(int32_t, self, 0x144);
                int32_t lim = FIELD(int32_t, self, 0x148);
                FIELD(int32_t, self, 0x144) = v - (v > lim ? 1 : 0);
            }
        } else if (r < 0) {
            if (FIELD(uint8_t, self, 0x12c) != 0) {
                int32_t v = FIELD(int32_t, self, 0x144);
                int32_t lim = FIELD(int32_t, self, 0x14c);
                FIELD(int32_t, self, 0x144) = v + (v < lim ? 1 : 0);
            }
        }
    }

    sub = self + 0xf0;
    {
        uint32_t start = FIELD(uint32_t, self, 0xdc8);
        int32_t cnt = 0;
        int big = 0;
        if (start != 0) {
            cnt = (int32_t)(FIELD(uint32_t, self, 0xdcc) - start) >> 4;
            big = ((uint32_t)cnt > 6);
        }
        if (!big) {
            if (FIELD(uint8_t, self, 0x12c) != 0) {
                FIELD(uint8_t, sub, 0x3c) = 0;
                FIELD(uint32_t, sub, 0x34) = 0xffffffffu;
            }
        } else {
            FIELD(uint32_t, sub, 0x58) = 0;
            FIELD(int32_t, sub, 0x5c) = cnt - 6;
        }
    }
    fn = FIELD(uint32_t, FIELD(uint32_t, sub, 0), 0x34);
    return CALL_THIS(fn, sub);
}
