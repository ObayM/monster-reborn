#include "../decomp.h"

GAME_FN(0x43fb80, THISCALL, void, sub_43fb80, (uint8_t *self)) {
    uint32_t fn;
    uint32_t x;
    uint32_t y;
    uint32_t *low;
    uint32_t *high;

    CALL(sub_4880e0, self);

    if (FIELD(uint8_t, self, 0x19) != 0) {
        return;
    }
    if (FIELD(uint32_t, self, 0x14) != 0) {
        return;
    }

    fn = *(uint32_t *)(FIELD(uint32_t, self, 0xe8) + 4);
    CALL_THIS(fn, (void *)(self + 0xe8),
              FIELD(uint32_t, self, 0x1c),
              FIELD(uint32_t, self, 0x20));

    fn = *(uint32_t *)(FIELD(uint32_t, self, 0x120) + 4);
    CALL_THIS(fn, (void *)(self + 0x120),
              FIELD(uint32_t, self, 0x1c),
              FIELD(uint32_t, self, 0x20));

    if ((uint8_t)CALL(Keys_IsPressed,
                           (uint8_t *)GAME_VAR(uint32_t, Keys_Object), 3) != 0) {
        low = (uint32_t *)((uint8_t *)guest_frame() + 4);
        high = (uint32_t *)((uint8_t *)guest_frame() + 8);

        fn = *(uint32_t *)(FIELD(uint32_t, self, 0xe8) + 0x10);
        CALL_THIS(fn, (void *)(self + 0xe8), low, high);

        x = FIELD(uint32_t, self, 0x1c) + *low;
        y = *high + FIELD(uint32_t, self, 0x20);

        CALL(sub_47fc80, GAME_VAR(uint32_t, Pointer_Object), 0, x, y);
        CALL(Sound_PlayMenu, 0);
    } else if ((uint8_t)CALL(Keys_IsPressed,
                                  (uint8_t *)GAME_VAR(uint32_t, Keys_Object), 4) != 0) {
        low = (uint32_t *)((uint8_t *)guest_frame() + 4);
        high = (uint32_t *)((uint8_t *)guest_frame() + 8);

        fn = *(uint32_t *)(FIELD(uint32_t, self, 0x120) + 0x10);
        CALL_THIS(fn, (void *)(self + 0x120), high, low);

        x = FIELD(uint32_t, self, 0x1c) + *high;
        y = *low + FIELD(uint32_t, self, 0x20);

        CALL(sub_47fc80, GAME_VAR(uint32_t, Pointer_Object), 0, x, y);
        CALL(Sound_PlayMenu, 0);
    }

    if (FIELD(uint32_t, self, 0x148) == 0) {
        if ((uint8_t)CALL(Keys_IsPressed,
                               (uint8_t *)GAME_VAR(uint32_t, Keys_Object), 6) != 0) {
            CALL(sub_43e5e0, self + 0xe8);
        }
    }
    if (FIELD(uint32_t, self, 0x148) != 0) {
        if ((uint8_t)CALL(Keys_IsPressed,
                               (uint8_t *)GAME_VAR(uint32_t, Keys_Object), 6) != 0) {
            CALL(sub_43e5e0, self + 0x120);
        }
    }

    if (FIELD(uint8_t, self, 0x10e) != 0) {
        FIELD(uint8_t, self, 0x19) = 1;
        FIELD(uint32_t, self, 0x10) = 1;
        CALL(Sound_PlayMenu, 1);
        return;
    }

    if (FIELD(uint8_t, self, 0x146) != 0) {
        FIELD(uint32_t, self, 0x10) = 0;
        FIELD(uint8_t, self, 0x19) = 1;
        CALL(Sound_PlayMenu, 1);
    }
}
