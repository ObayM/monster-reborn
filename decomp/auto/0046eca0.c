#include "../decomp.h"

/* Emits 1-3 layout-position calls on the object passed as the argument, using this+0x64's slot table */
GAME_FN(0x46eca0, THISCALL, uint32_t, DetailBar_Draw, (uint8_t *self, uint32_t *arg)) {
    volatile int32_t slot;
    uint8_t *panel;
    int32_t extra = 3;
    int32_t state;

    if (FIELD(uint8_t, self, 0x3c) == 0) return 0;
    panel = self + 0x64;
    state = FIELD(int32_t, self, 0x28);

    if (state == -1 || state == 1) {
        uint32_t *pool;
        slot = (state == -1) ? 2 : 3;
        pool = FIELD(uint32_t *, self, 0xb4);
        CALL_THIS(((uint32_t *)*pool)[0], pool, (uint32_t)&slot);
        CALL_THIS(((uint32_t *)FIELD(uint32_t, panel, 0))[2], panel, (uint32_t)slot, 0xffffffffu);
        FIELD(uint32_t, FIELD(uint8_t *, panel, 0x28), (int32_t)slot * 4) = 0;
        {
            int32_t y;
            int32_t x;
            if (state == 1) {
                y = FIELD(int32_t, self, 0x4c) + FIELD(int32_t, self, 0x44) +
                    FIELD(int32_t, self, 0x20) + FIELD(int32_t, self, 0x1c);
            } else {
                y = FIELD(int32_t, self, 0x20) + FIELD(int32_t, self, 0x1c);
            }
            x = FIELD(int32_t, self, 0x18) + FIELD(int32_t, self, 0x14);
            CALL_THIS(((uint32_t *)*arg)[2], arg,
                      FIELD(uint32_t, FIELD(uint8_t *, panel, 0x60), (int32_t)slot * 8 + 4),
                      (uint32_t)x, (uint32_t)y, 0, 0, 0);
        }
    }

    if (FIELD(int32_t, self, 0x2c) == 3) {
        extra = FIELD(int32_t, self, 0x30);
    } else {
        int32_t width = FIELD(int32_t, self, 0x4c) - FIELD(int32_t, self, 0x48);
        int32_t height = FIELD(int32_t, self, 0x54) - FIELD(int32_t, self, 0x58);
        int32_t depth = FIELD(int32_t, self, 0x5c) - FIELD(int32_t, self, 0x58);
        int32_t half = (depth - (depth >> 31)) >> 1;
        extra = (int32_t)((int64_t)(int32_t)(half + width * height) / depth);
    }

    {
        uint32_t *pool = FIELD(uint32_t *, self, 0xb4);
        int32_t y;
        int32_t x;
        slot = 0;
        CALL_THIS(((uint32_t *)*pool)[0], pool, (uint32_t)&slot);
        CALL_THIS(((uint32_t *)FIELD(uint32_t, panel, 0))[2], panel, (uint32_t)slot, 0xffffffffu);
        FIELD(uint32_t, FIELD(uint8_t *, panel, 0x28), (int32_t)slot * 4) = 0;
        y = FIELD(int32_t, self, 0x44) + FIELD(int32_t, self, 0x20) +
            FIELD(int32_t, self, 0x1c) + extra;
        x = FIELD(int32_t, self, 0x18) + FIELD(int32_t, self, 0x14);
        CALL_THIS(((uint32_t *)*arg)[2], arg,
                  FIELD(uint32_t, FIELD(uint8_t *, panel, 0x60), (int32_t)slot * 8 + 4),
                  (uint32_t)x, (uint32_t)y, 0, 0, 0);
    }
    return 0;
}
