#include "../types/pad.h"

/* forgets the impl, deleting it first if the pad owned it */
GAME_FN(0x5479e0, THISCALL, uint32_t, Pad_DropDevice, (Pad *self)) {
    uint8_t owned = self->owns;
    self->owns = 0;
    if (owned == 0) {
        self->impl = NULL;
        return 0;
    }
    void *impl = self->impl;
    self->impl = NULL;
    if (impl != NULL)
        VCALL(impl, PAD_DEVICE_DELETE, 1);
    return 0;
}
