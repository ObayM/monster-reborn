#include "../decomp.h"

/* per-frame scroll/selection adjust: moves the value at +0x54 within [+0x58, +0x5c] based on input */
static void ScrollStepUp_41b250(uint32_t obj) {
    int32_t v = (int32_t)(FIELD(uint32_t, obj, 0x54) - FIELD(uint32_t, obj, 0x60));
    int32_t lo = (int32_t)FIELD(uint32_t, obj, 0x58);
    if (!(v > lo)) v = lo;
    FIELD(uint32_t, obj, 0x54) = (uint32_t)v;
}

static void ScrollStepDown_41b250(uint32_t obj) {
    int32_t v = (int32_t)(FIELD(uint32_t, obj, 0x60) + FIELD(uint32_t, obj, 0x54));
    int32_t hi = (int32_t)FIELD(uint32_t, obj, 0x5c);
    if (!(v < hi)) v = hi;
    FIELD(uint32_t, obj, 0x54) = (uint32_t)v;
}

GAME_FN(0x41b250, THISCALL, uint32_t, Scroll_Update, (uint32_t self)) {
    uint32_t obj = FIELD(uint32_t, self, 0x1dc);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x34), obj);

    uint32_t mgr = GAME_VAR(uint32_t, 0x5f33e0);
    int32_t r = (int32_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, mgr, 0), 0x44), mgr);

    if (r > 0) {
        obj = FIELD(uint32_t, self, 0x1dc);
        if (FIELD(uint8_t, obj, 0x3c) != 0) {
            ScrollStepUp_41b250(obj);
        }
    } else if (r < 0) {
        obj = FIELD(uint32_t, self, 0x1dc);
        if (FIELD(uint8_t, obj, 0x3c) != 0) {
            ScrollStepDown_41b250(obj);
        }
    }

    uint32_t raw = CALL(Keys_IsPressed, GAME_VAR(uint32_t, Keys_Object), 0x17);
    if ((uint8_t)raw != 0) {
        obj = FIELD(uint32_t, self, 0x1dc);
        if (FIELD(uint8_t, obj, 0x3c) == 0) return obj;
        ScrollStepUp_41b250(obj);
        return obj;
    }

    raw = CALL(Keys_IsPressed, GAME_VAR(uint32_t, Keys_Object), 0x18);
    if ((uint8_t)raw == 0) return raw;
    obj = FIELD(uint32_t, self, 0x1dc);
    if (FIELD(uint8_t, obj, 0x3c) == 0) return obj;
    ScrollStepDown_41b250(obj);
    return obj;
}
