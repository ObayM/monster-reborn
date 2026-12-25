#include "../types/tutorial.h"

/* constructs the object: runs two initialization calls, sets its vtable, registers it globally, and initializes table fields */
GAME_FN(0x48d8f0, THISCALL, Chat *, Chat_Construct, (Chat *self)) {
    CALL(ScreenObject_Construct, self, 3);
    CALL(Array_ConstructEach, &self->balloons[0], 0xc4, 2, AT_Balloon_Construct, AT_Balloon_Destruct);
    CALL(Array_ConstructEach, &self->lines[0], 0x10, 2, AT_Vector_ConstructElement, AT_RefString_Tidy);

    self->object.vtbl = ADDR(Chat_Vtable);
    Chat_Instance = (uint32_t)self;
    self->object.layer = 0xffffff00u;

    for (int i = 0; i < 2; i++) {
        self->time_left[i] = 0;
        FIELD(uint32_t, &self->balloons[i], 0x08) = 4;
    }

    return self;
}
