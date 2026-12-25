#include "../types/direct_input.h"

/* Constructor: registers the message vtable and shares the global DirectInput singleton, creating it for the first user */
GAME_FN(0x4a6580, THISCALL, void *, DirectKeyboard_Construct, (DirectKeyboard *self)) {
    CALL(Buttons_Construct, self);
    self->keys.vtbl = ADDR(MessageHandler_Vtable);
    self->message_vtbl = ADDR(DirectKeyboard_MessageVtable);
    self->keys.vtbl = ADDR(DirectKeyboard_Vtable);

    if (DirectInput_Users++ == 0) {
        uint8_t owned = DirectInput_Owned;
        uint32_t old = DirectInput_Object;
        DirectInput_Owned = 0;
        DirectInput_Object = 0;
        if (owned && old) VCALL(old, 0, 1);
        uint32_t mem = CALL(Mem_Alloc, 0x10);
        DirectInput_Object = mem ? CALL(DirectInput_Construct, mem) : 0;
        DirectInput_Owned = 1;
    }
    self->device = 0;
    CALL(DirectKeyboard_Open, self);
    return self;
}
