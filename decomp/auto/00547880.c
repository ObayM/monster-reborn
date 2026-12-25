#include "../types/pad.h"

/* destructor: resets the vtable, drops the device, releases an owned impl, then the base destructor */
GAME_FN(0x547880, THISCALL, uint32_t, Pad_Destruct, (Pad *self)) {
    FIELD(uint32_t, self, 0) = ADDR(Pad_Vtable);
    CALL(Pad_DropDevice, self);
    if (self->owns) {
        void *impl = self->impl;
        if (impl != NULL)
            VCALL(impl, PAD_DEVICE_DELETE, 1);
    }
    return CALL(Buttons_Destruct, self);
}
