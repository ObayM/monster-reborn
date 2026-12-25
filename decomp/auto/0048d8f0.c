#include "../decomp.h"

/* constructs the object: runs two initialization calls, sets its vtable, registers it globally, and initializes table fields */
GAME_FN(0x48d8f0, THISCALL, uint8_t *, Chat_Construct, (uint8_t *self)) {
    int i;

    CALL(ScreenObject_Construct, self, 3);
    CALL(Array_ConstructEach, (uint32_t)(self + 0x10), 0xc4u, 2u, AT_Balloon_Construct, AT_Balloon_Destruct);
    CALL(Array_ConstructEach, (uint32_t)(self + 0x198), 0x10u, 2u, AT_Vector_ConstructElement, AT_RefString_Tidy);

    FIELD(uint32_t, self, 0x00) = ADDR(Chat_Vtable);
    Chat_Instance = (uint32_t)self;
    FIELD(uint32_t, self, 0x0c) = 0xffffff00u;

    for (i = 0; i != 2; i = i + 1) {
        FIELD(uint32_t, self, 0x1b8 + i * 4) = 0;
        FIELD(uint32_t, self, 0x18 + i * 0xc4) = 4;
    }

    return self;
}
