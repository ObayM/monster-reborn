#include "../decomp.h"

/* hit test: is point (x, y) inside this widget's centered rect (3/10-narrower on the far side in mode 3) */
GAME_FN(0x46aef0, THISCALL, uint32_t, Widget_HitTest_46aef0, (uint32_t *self, int32_t x, int32_t y)) {
    int32_t idx, w, h, cx, cy, hw, hh;
    uint32_t mgr;
    uint32_t obj;
    uint32_t r;

    r = CALL_THIS(((uint32_t *)self[0])[1], self);
    if ((r & 0xff) != 0) return 0;

    mgr = GAME_VAR(uint32_t, 0x5f2ff4);
    if ((int32_t)FIELD(int32_t, self, 0x74) > 0x7f) {
        idx = FIELD(int32_t, self, 0x14);
        {
            uint32_t o = FIELD(uint32_t, mgr, 0x50);
            CALL_THIS(((uint32_t *)FIELD(uint32_t, o, 0))[0], o, (uint32_t)&idx);
        }
        CALL_THIS(((uint32_t *)FIELD(uint32_t, mgr, 0))[2], mgr, (uint32_t)idx, 0xffffffffu);
        FIELD(uint32_t, FIELD(uint32_t, mgr, 0x28), idx * 4) = 0;
    } else {
        idx = 0;
        {
            uint32_t o = FIELD(uint32_t, mgr, 0x50);
            CALL_THIS(((uint32_t *)FIELD(uint32_t, o, 0))[0], o, (uint32_t)&idx);
        }
        CALL_THIS(((uint32_t *)FIELD(uint32_t, mgr, 0))[2], mgr, (uint32_t)idx, 0xffffffffu);
        FIELD(uint32_t, FIELD(uint32_t, mgr, 0x28), idx * 4) = 0;
    }
    obj = FIELD(uint32_t, FIELD(uint32_t, mgr, 0x60), idx * 8 + 4);
    CALL_THIS(((uint32_t *)FIELD(uint32_t, obj, 0))[0x38 / 4], obj, (uint32_t)&w, (uint32_t)&h);

    cx = FIELD(int32_t, self, 0x54);
    cy = FIELD(int32_t, self, 0x58);

    if (FIELD(int32_t, self, 0x18) == 3) {
        hw = w / 2;
        if (x < cx - hw) return 0;
        if (x >= (w * 7) / 10 - hw + cx) return 0;
        hh = h / 2;
        if (y < cy - hh) return 0;
        if (y >= (h * 7) / 10 - hh + cy) return 0;
        return 1;
    } else {
        hw = w / 2;
        if (x < cx - hw) return 0;
        if (x >= cx + hw) return 0;
        hh = h / 2;
        if (y < cy - hh) return 0;
        if (y >= cy + hh) return 0;
        return 1;
    }
}
