#include "../decomp.h"

/* tears down the pad, the DirectInput keyboard and the key bindings of one key setup */
GAME_FN(0x4105c0, THISCALL, uint32_t, GameKeys_Destruct, (void *self)) {
    CALL(Pad_Destruct, (uint8_t *)self + 0x7e0);
    CALL(DirectKeyboard_Destruct, (uint8_t *)self + 0x5cc);
    return CALL(KeyBindings_Destruct, self);
}
