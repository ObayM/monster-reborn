#include "../decomp.h"

/* per-frame entity update: ticks an embedded subsystem, clamps a position field using a global counter, and advances an animation state */
GAME_FN(0x46f230, THISCALL, uint32_t, sub_46f230, (uint8_t *self)) {
    uint8_t *obj1 = self + 0x2fc;
    uint32_t vt1 = *(uint32_t *)obj1;
    CALL_THIS(*(uint32_t *)(vt1 + 0x34), obj1);

    uint32_t *gobj = (uint32_t *)GAME_VAR(uint32_t, 0x5f33e0);
    int32_t slots[2] = {0, 0};
    uint32_t vt2 = *gobj;
    CALL_THIS(*(uint32_t *)(vt2 + 4), gobj, &slots[0], &slots[1]);

    if ((int32_t)slots[0] < 0xe0 ||
        *(uint32_t *)(GAME_VAR(uint32_t, 0x5f3390) + 0xbf4) != 0) {
        uint32_t *obj = (uint32_t *)GAME_VAR(uint32_t, 0x5f33e0);
        uint32_t vt = *obj;
        int32_t d = (int32_t)CALL_THIS(*(uint32_t *)(vt + 0x44), obj);
        if (d > 0) {
            if (*(uint8_t *)(self + 0x338) != 0) {
                int32_t v = *(int32_t *)(self + 0x350) - *(int32_t *)(self + 0x35c);
                int32_t lim = *(int32_t *)(self + 0x354);
                if (v <= lim) v = lim;
                *(int32_t *)(self + 0x350) = v;
            }
        } else if (d < 0) {
            if (*(uint8_t *)(self + 0x338) != 0) {
                int32_t v = *(int32_t *)(self + 0x35c) + *(int32_t *)(self + 0x350);
                int32_t lim = *(int32_t *)(self + 0x358);
                if (v >= lim) v = lim;
                *(int32_t *)(self + 0x350) = v;
            }
        }
    }

    uint32_t a = *(uint32_t *)(self + 0x14);
    uint32_t b = *(uint32_t *)(self + 0x10);
    if (a != b) {
        *(uint32_t *)(self + 0x1ec) = a;
        uint32_t st = *(uint32_t *)(self + 0x1e8);
        if (st == 0) {
            *(uint32_t *)(self + 0x1e8) = 1;
            *(uint32_t *)(self + 0x1e4) = 0xf0;
            return 0;
        }
        if (st == 2) {
            *(uint32_t *)(self + 0x1e8) = 3;
            *(uint32_t *)(self + 0x1e4) = 0x100;
            return 2;
        }
        *(uint32_t *)(self + 0x1e8) = 1;
        *(uint32_t *)(self + 0x1e4) = 0;
        return st;
    }
    return a;
}
