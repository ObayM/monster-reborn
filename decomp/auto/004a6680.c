#include "../types/direct_input.h"

/* Destructor: restores the vtables, closes the device and lets go of the shared DirectInput singleton */
GAME_FN(0x4a6680, THISCALL, uint32_t, DirectKeyboard_Destruct, (DirectKeyboard *self)) {
    self->keys.vtbl = ADDR(DirectKeyboard_Vtable);
    self->message_vtbl = ADDR(DirectKeyboard_MessageVtable);
    CALL(DirectKeyboard_Close, self);
    if (--DirectInput_Users == 0) {
        uint8_t owned = DirectInput_Owned;
        DirectInput_Owned = 0;
        if (owned) {
            void **obj = GAME_VAR(void **, ADDR(DirectInput_Object));
            DirectInput_Object = 0;
            if (obj != NULL) {
                CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
            }
        } else {
            DirectInput_Object = 0;
        }
    }
    return CALL(Buttons_Destruct, self);
}
