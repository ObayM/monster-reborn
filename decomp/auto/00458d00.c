#include "../decomp.h"

/* constructor: sets vtable/field and lazily initializes a global state object */
GAME_FN(0x458d00, THISCALL, uint32_t *, sub_458d00, (uint32_t *self)) {
    CALL_THIS(0x45cf80, self, 2);
    FIELD(uint32_t, self, 0x00) = 0x5db424;
    FIELD(uint32_t, self, 0x0c) = 0xffffff00;

    uint32_t *p = (uint32_t *)GAME_VAR(uint32_t, 0x5f3400);
    if (p != 0 && *(uint8_t *)((uint8_t *)p + 4) == 0) {
        ((uint8_t *)p)[5] = 1;

        p = (uint32_t *)GAME_VAR(uint32_t, 0x5f3400);
        FIELD(uint32_t, p, 0x08) = 0;

        p = (uint32_t *)GAME_VAR(uint32_t, 0x5f3400);
        FIELD(uint32_t, p, 0x10) = 0x20;
    }
    return self;
}
