#include "../decomp.h"

/* Emits 1-3 layout-position calls on the object passed as the argument, using this+0x64's slot table */
GAME_FN(0x46eca0, THISCALL, uint32_t, DetailBar_Draw, (uint8_t *self, uint32_t *arg)) {
    volatile int32_t local;
    uint8_t *obj;
    int32_t extra = 3;
    int32_t state;

    if (FIELD(uint8_t, self, 0x3c) == 0) return 0;
    obj = self + 0x64;
    state = FIELD(int32_t, self, 0x28);

    if (state == -1 || state == 1) {
        uint32_t *o4;
        local = (state == -1) ? 2 : 3;
        o4 = FIELD(uint32_t *, self, 0xb4);
        CALL_THIS(((uint32_t *)*o4)[0], o4, (uint32_t)&local);
        CALL_THIS(((uint32_t *)FIELD(uint32_t, obj, 0))[2], obj, (uint32_t)local, 0xffffffffu);
        FIELD(uint32_t, FIELD(uint8_t *, obj, 0x28), (int32_t)local * 4) = 0;
        {
            int32_t b;
            int32_t a;
            if (state == 1) {
                b = FIELD(int32_t, self, 0x4c) + FIELD(int32_t, self, 0x44) +
                    FIELD(int32_t, self, 0x20) + FIELD(int32_t, self, 0x1c);
            } else {
                b = FIELD(int32_t, self, 0x20) + FIELD(int32_t, self, 0x1c);
            }
            a = FIELD(int32_t, self, 0x18) + FIELD(int32_t, self, 0x14);
            CALL_THIS(((uint32_t *)*arg)[2], arg,
                      FIELD(uint32_t, FIELD(uint8_t *, obj, 0x60), (int32_t)local * 8 + 4),
                      (uint32_t)a, (uint32_t)b, 0, 0, 0);
        }
    }

    if (FIELD(int32_t, self, 0x2c) == 3) {
        extra = FIELD(int32_t, self, 0x30);
    } else {
        int32_t w = FIELD(int32_t, self, 0x4c) - FIELD(int32_t, self, 0x48);
        int32_t h = FIELD(int32_t, self, 0x54) - FIELD(int32_t, self, 0x58);
        int32_t d = FIELD(int32_t, self, 0x5c) - FIELD(int32_t, self, 0x58);
        int32_t half = (d - (d >> 31)) >> 1;
        extra = (int32_t)((int64_t)(int32_t)(half + w * h) / d);
    }

    {
        uint32_t *o4 = FIELD(uint32_t *, self, 0xb4);
        int32_t a, b;
        local = 0;
        CALL_THIS(((uint32_t *)*o4)[0], o4, (uint32_t)&local);
        CALL_THIS(((uint32_t *)FIELD(uint32_t, obj, 0))[2], obj, (uint32_t)local, 0xffffffffu);
        FIELD(uint32_t, FIELD(uint8_t *, obj, 0x28), (int32_t)local * 4) = 0;
        b = FIELD(int32_t, self, 0x44) + FIELD(int32_t, self, 0x20) +
            FIELD(int32_t, self, 0x1c) + extra;
        a = FIELD(int32_t, self, 0x18) + FIELD(int32_t, self, 0x14);
        CALL_THIS(((uint32_t *)*arg)[2], arg,
                  FIELD(uint32_t, FIELD(uint8_t *, obj, 0x60), (int32_t)local * 8 + 4),
                  (uint32_t)a, (uint32_t)b, 0, 0, 0);
    }
    return 0;
}
