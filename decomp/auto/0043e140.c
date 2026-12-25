#include "../decomp.h"

/* per-frame mouse drag handling for a UI object: tracks cursor offset while dragging and clamps it */
GAME_FN(0x43e140, THISCALL, uint8_t, Popup_Drag, (uint8_t *self)) {
    int32_t x, y;
    uint32_t r;
    uint8_t *mouse;

    r = FIELD(uint32_t, self, 0x14);
    if (r != 0) {
        return r & ~0xffu;
    }
    if (FIELD(uint8_t, self, 0x19) != 0) {
        return CALL_THIS(((uint32_t *)FIELD(uint32_t, self, 0))[6], self);
    }
    mouse = GAME_VAR(uint8_t *, ADDR(Mouse_Object));
    CALL_THIS(((uint32_t *)FIELD(uint32_t, mouse, 0))[1], mouse, (uint32_t)&x, (uint32_t)&y);

    if (FIELD(uint8_t, self, 0x18) != 0) {
        if ((CALL_THIS(((uint32_t *)FIELD(uint32_t, mouse, 0))[3], mouse) & 0xff) == 0) {
            FIELD(uint8_t, self, 0x18) = 0;
            return 1;
        }
        {
            int32_t ny = y - FIELD(int32_t, self, 0x28);
            int32_t nx = x - FIELD(int32_t, self, 0x24);
            int32_t w = FIELD(int32_t, self, 0x2c);
            int32_t h;
            int32_t lim;
            FIELD(int32_t, self, 0x20) = ny;
            FIELD(int32_t, self, 0x1c) = nx;
            lim = w / 4 + 0x320;
            if (nx > lim) {
                FIELD(int32_t, self, 0x1c) = lim;
            } else {
                lim = -(w / 4);
                if (nx < lim) {
                    FIELD(int32_t, self, 0x1c) = lim;
                }
            }
            h = FIELD(int32_t, self, 0x30);
            lim = h / 4 + 0x258;
            if (ny > lim) {
                FIELD(int32_t, self, 0x20) = lim;
                return 1;
            }
            lim = -(h / 4);
            if (ny < lim) {
                FIELD(int32_t, self, 0x20) = lim;
            }
            return 1;
        }
    }

    CALL_THIS(((uint32_t *)FIELD(uint32_t, self, 0))[8], self, (uint32_t)mouse);
    r = CALL_THIS(((uint32_t *)FIELD(uint32_t, self, 0))[6], self);
    if ((r & 0xff) == 0) {
        return r & ~0xffu;
    }
    if ((CALL_THIS(((uint32_t *)FIELD(uint32_t, mouse, 0))[0xb], mouse) & 0xff) != 0) {
        int32_t a = x - FIELD(int32_t, self, 0x1c);
        int32_t b = y - FIELD(int32_t, self, 0x20);
        FIELD(uint8_t, self, 0x18) = 1;
        FIELD(int32_t, self, 0x24) = a;
        FIELD(int32_t, self, 0x28) = b;
        CALL_THIS(((uint32_t *)FIELD(uint32_t, mouse, 0))[6], mouse);
    }
    return 1;
}
