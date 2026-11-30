#include "../decomp.h"

/* per-frame update: tracks the owner object's position/state, advances counters at 0xc0 and 0xcc */
#define VT(o, off) (((uint32_t *)FIELD(uint32_t, (o), 0))[(off) / 4])

GAME_FN(0x461ab0, THISCALL, void, sub_461ab0, (uint32_t *self)) {
    int32_t x, y;
    uint32_t obj = FIELD(uint32_t, self, 0x9c);
    int32_t oldx, oldy;

    CALL_THIS(VT(obj, 4), obj, &x, &y);
    if ((uint8_t)CALL_THIS(VT(self, 0x18), self) &&
        (uint8_t)CALL_THIS(VT(FIELD(uint32_t, self, 0x9c), 0x2c), FIELD(uint32_t, self, 0x9c))) {
        FIELD(int32_t, self, 0xa8) = FIELD(int32_t, self, 0xa0) - x;
        FIELD(int32_t, self, 0xac) = FIELD(int32_t, self, 0xa4) - y;
        FIELD(uint8_t, self, 0xb8) = 1;
    } else if (FIELD(uint8_t, self, 0xb8) != 0) {
        uint32_t o = FIELD(uint32_t, self, 0x9c);
        if ((uint8_t)CALL_THIS(VT(o, 0x38), o)) {
            FIELD(int32_t, self, 0xa0) = FIELD(int32_t, self, 0xa8) + x;
            FIELD(int32_t, self, 0xa4) = FIELD(int32_t, self, 0xac) + y;
            FIELD(uint8_t, self, 0xb8) = 0;
        }
    }

    if (FIELD(int32_t, self, 0xc0) < 0x80) {
        FIELD(int32_t, self, 0xc0) += 0xc;
    } else {
        int32_t s = FIELD(int32_t, self, 0xc4);
        if (s == 1) {
            FIELD(int32_t, self, 0xc4) = 2;
            CALL_THIS(VT(self, 0x10), self);
        } else if (s == 3 || s == 5) {
            FIELD(int32_t, self, 0xc4) = 4;
            CALL_THIS(VT(self, 0x14), self);
        }
    }

    obj = FIELD(uint32_t, self, 0x9c);
    oldx = FIELD(int32_t, self, 0xd0);
    oldy = FIELD(int32_t, self, 0xd4);
    FIELD(uint8_t, self, 0xc8) = 0;
    FIELD(uint8_t, self, 0xd8) = 0;
    CALL_THIS(VT(obj, 4), obj, &x, &y);
    {
        int32_t cnt = FIELD(int32_t, self, 0xcc);
        FIELD(int32_t, self, 0xd0) = x;
        obj = FIELD(uint32_t, self, 0x9c);
        FIELD(int32_t, self, 0xd4) = y;
        FIELD(int32_t, self, 0xcc) = cnt + 1;
    }
    if ((uint8_t)CALL_THIS(VT(obj, 0x2c), obj)) {
        if (FIELD(int32_t, self, 0xcc) < 0xc) {
            FIELD(uint8_t, self, 0xd8) = 1;
            FIELD(int32_t, self, 0xcc) = 0xc;
        }
        FIELD(int32_t, self, 0xcc) = 0;
    }
    if (oldx != x || oldy != y) {
        FIELD(int32_t, self, 0xcc) = 0xc;
    }
}
