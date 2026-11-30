#include "../decomp.h"

/* per-frame scroll/selection adjust: steps the value at +0x54 of the child object by its step (+0x60), clamped to [+0x58, +0x5c] */
static void ScrollStepUp_41b250(uint32_t obj) {
    int32_t v = FIELD(int32_t, obj, 0x54) - FIELD(int32_t, obj, 0x60);
    int32_t lo = FIELD(int32_t, obj, 0x58);
    if (!(v > lo)) v = lo;
    FIELD(int32_t, obj, 0x54) = v;
}

static void ScrollStepDown_41b250(uint32_t obj) {
    int32_t v = FIELD(int32_t, obj, 0x60) + FIELD(int32_t, obj, 0x54);
    int32_t hi = FIELD(int32_t, obj, 0x5c);
    if (!(v < hi)) v = hi;
    FIELD(int32_t, obj, 0x54) = v;
}

GAME_FN(0x41b250, THISCALL, void, Scroll_Update_41b250, (uint32_t self)) {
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

    if ((uint8_t)CALL_THIS(0x5664a0, GAME_VAR(uint32_t, 0x5f33bc), 0x17) != 0) {
        obj = FIELD(uint32_t, self, 0x1dc);
        if (FIELD(uint8_t, obj, 0x3c) == 0) return;
        ScrollStepUp_41b250(obj);
    } else {
        if ((uint8_t)CALL_THIS(0x5664a0, GAME_VAR(uint32_t, 0x5f33bc), 0x18) == 0) return;
        obj = FIELD(uint32_t, self, 0x1dc);
        if (FIELD(uint8_t, obj, 0x3c) == 0) return;
        ScrollStepDown_41b250(obj);
    }
}
