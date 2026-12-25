#include "../decomp.h"

/* per-frame update: refreshes anchor coords, runs scripted event/state machine, steps input values, updates view */
GAME_FN(0x474fc0, THISCALL, uint32_t, WarningWindow_Update, (uint8_t *self)) {
    uint32_t outA = 0, outB = 0;
    uint32_t vt;
    int32_t idx, count;

    CALL(Panel_GetPosition, self, &outA, &outB);
    FIELD(uint32_t, self, 0xa4) = outB;
    FIELD(uint32_t, self, 0xa0) = outA;

    if (FIELD(int32_t, self, 0xc4) == 2) {
        uint8_t c = (uint8_t)CALL(Keys_IsPressed, (uint32_t)Game_Instance + 0x410, 0x14);
        if (c == 0) {
            uint32_t o = FIELD(uint32_t, self, 0x9c);
            uint32_t ovt = *(uint32_t *)(uintptr_t)o;
            c = (uint8_t)CALL_THIS(*(uint32_t *)(uintptr_t)(ovt + 0x28), o);
        }
        if (c != 0) {
            if (FIELD(uint8_t, self, 0xc8) == 0) {
                uint32_t svt = FIELD(uint32_t, self, 0);
                if ((uint8_t)CALL_THIS(*(uint32_t *)(uintptr_t)(svt + 4), self) == 0) {
                    FIELD(uint32_t, self, 0xc0) = 0;
                    FIELD(uint32_t, self, 0xc4) = 5;
                    CALL(PointerGlide_Start, Pointer_Object,
                              FIELD(uint32_t, self, 0xb0), FIELD(uint32_t, self, 0xb4));
                }
            }
            CALL(Sound_Play, 0x10000002u, 0);
        }

        idx = FIELD(int32_t, self, 0xbc);
        if (GAME_VAR(int32_t, ADDR(WarningWindow_ButtonCounts) + (uint32_t)idx * 4u) > 0) {
            uint8_t *obj = self + 0x1e8;
            int32_t i = 0;
            for (;;) {
                uint32_t ovt = *(uint32_t *)obj;
                uint32_t durp = *(uint32_t *)(obj + 0x18);
                int32_t dur = *(int32_t *)(uintptr_t)(durp + 4);
                int32_t q = dur / 1000;
                int32_t r = dur % 1000;
                CALL_THIS(*(uint32_t *)(uintptr_t)(ovt + 0x10), obj,
                          (uint32_t)FIELD(int32_t, self, 0xa0) + (uint32_t)q,
                          (uint32_t)FIELD(int32_t, self, 0xa4) + (uint32_t)r);
                ovt = *(uint32_t *)obj;
                CALL_THIS(*(uint32_t *)(uintptr_t)(ovt + 8), obj);
                i++;
                obj += 0xc8;
                if (i >= GAME_VAR(int32_t, ADDR(WarningWindow_ButtonCounts) + (uint32_t)FIELD(int32_t, self, 0xbc) * 4u))
                    break;
            }
        }

        idx = FIELD(int32_t, self, 0xbc);
        count = GAME_VAR(int32_t, ADDR(WarningWindow_ButtonCounts) + (uint32_t)idx * 4u);
        if (count > 0) {
            uint8_t *p = self + 0x2ac;
            int32_t j = 0;
            while (j < count) {
                if (*p != 0) {
                    FIELD(int32_t, self, 0x2b0u + (uint32_t)idx * 4u) = j;
                    *(uint8_t *)(self + (uint32_t)j * 200u + 0x2abu) = 0;
                    FIELD(uint32_t, self, 0xc0) = 0;
                    FIELD(uint32_t, self, 0xc4) = 3;
                    CALL(PointerGlide_Start, Pointer_Object,
                              FIELD(uint32_t, self, 0xb0), FIELD(uint32_t, self, 0xb4));
                    CALL(Sound_Play, 0x10000001u, 0);
                    break;
                }
                j++;
                p += 0xc8;
            }
        }
    }

    if ((uint8_t)CALL(Keys_IsHeld, (uint32_t)Keys_Object, 4) != 0 &&
        FIELD(uint8_t, self, 0x12c) != 0) {
        int32_t a = (int32_t)((uint32_t)FIELD(int32_t, self, 0x144) + (uint32_t)FIELD(int32_t, self, 0x150));
        int32_t hi = FIELD(int32_t, self, 0x14c);
        if (a >= hi) a = hi;
        FIELD(int32_t, self, 0x144) = a;
    }
    if ((uint8_t)CALL(Keys_IsHeld, (uint32_t)Keys_Object, 3) != 0 &&
        FIELD(uint8_t, self, 0x12c) != 0) {
        int32_t d = (int32_t)((uint32_t)FIELD(int32_t, self, 0x144) - (uint32_t)FIELD(int32_t, self, 0x150));
        int32_t lo = FIELD(int32_t, self, 0x148);
        if (d <= lo) d = lo;
        FIELD(int32_t, self, 0x144) = d;
    }
    if ((uint8_t)CALL(Keys_IsHeld, (uint32_t)Keys_Object, 1) != 0 &&
        FIELD(uint8_t, self, 0x12c) != 0) {
        int32_t cur = FIELD(int32_t, self, 0x144);
        if (cur > FIELD(int32_t, self, 0x148))
            cur = (int32_t)((uint32_t)cur - 1u);
        FIELD(int32_t, self, 0x144) = cur;
    }
    if ((uint8_t)CALL(Keys_IsHeld, (uint32_t)Keys_Object, 2) != 0 &&
        FIELD(uint8_t, self, 0x12c) != 0) {
        int32_t cur = FIELD(int32_t, self, 0x144);
        if (cur < FIELD(int32_t, self, 0x14c))
            cur = (int32_t)((uint32_t)cur + 1u);
        FIELD(int32_t, self, 0x144) = cur;
    }

    vt = FIELD(uint32_t, self, 0xf0);
    CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 4), self + 0xf0,
              (uint32_t)FIELD(int32_t, self, 0xa0) + 0x11bu,
              (uint32_t)FIELD(int32_t, self, 0xa4) + 0x29u);
    vt = FIELD(uint32_t, self, 0xf0);
    CALL_THIS(*(uint32_t *)(uintptr_t)(vt + 0x34), self + 0xf0);
    return CALL(Panel_Update, self);
}
