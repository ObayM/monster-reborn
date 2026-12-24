#include "../decomp.h"

/* resets the object's vtable and tail-calls its common/base destructor */
GAME_FN(0x43a590, THISCALL, uint32_t, Object_ResetVtableAndDestroy_43a590, (uint32_t *self)) {
    *self = 0x5dac44u;
    guest_shift(4);
    return CALL_THIS(0x45cfe0, self);
}
