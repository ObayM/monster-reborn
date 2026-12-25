#include "../decomp.h"

/* destroys three subobjects of this object at offsets 0x7e0, 0x5cc and 0x0 */
GAME_FN(0x4486a0, THISCALL, uint32_t, TextInput_Destruct, (void *self)) {
    CALL(Pad_Destruct, (void *)((char *)self + 0x7e0));
    CALL(DirectKeyboard_Destruct, (void *)((char *)self + 0x5cc));
    return CALL(KeyBindings_Destruct, self);
}
