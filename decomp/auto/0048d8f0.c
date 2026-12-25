#include "../decomp.h"

/* constructs the object: runs two initialization calls, sets its vtable, registers it globally, and initializes table fields */
GAME_FN(0x48d8f0, THISCALL, uint8_t *, sub_48d8f0, (uint8_t *self)) {
    int i;

    CALL(sub_45cf80, self, 3);
    CALL(Array_ForEachStride, (uint32_t)(self + 0x10), 0xc4u, 2u, 0x48c1b0u, 0x484a40u);
    CALL(Array_ForEachStride, (uint32_t)(self + 0x198), 0x10u, 2u, 0x4597b0u, AT_RefStr_Release);

    FIELD(uint32_t, self, 0x00) = 0x5dbde4u;
    GAME_VAR(uint32_t, 0x5f340c) = (uint32_t)self;
    FIELD(uint32_t, self, 0x0c) = 0xffffff00u;

    for (i = 0; i != 2; i = i + 1) {
        FIELD(uint32_t, self, 0x1b8 + i * 4) = 0;
        FIELD(uint32_t, self, 0x18 + i * 0xc4) = 4;
    }

    return self;
}
