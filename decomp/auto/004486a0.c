#include "../decomp.h"

/* Destroys the pad and keyboard that belong to the key bindings. */
GAME_FN(0x4486a0, THISCALL, uint32_t, TextInput_Destruct, (void *self)) {
    CALL(Pad_Destruct, (uint8_t *)self + 0x7e0);
    CALL(DirectKeyboard_Destruct, (uint8_t *)self + 0x5cc);
    return CALL(KeyBindings_Destruct, self);
}
