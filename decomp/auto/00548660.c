#include "../types/pad.h"

/* tears down the object referenced at 0x22c: calls vtable[0x20] then vtable[8], then clears flags */
GAME_FN(0x548660, THISCALL, uint32_t, DirectPad_Release, (DirectPad *self)) {
    void *device = (void *)self->input;
    if (device != NULL) {
        uint32_t fn = *(uint32_t *)(*(uint32_t *)device + 0x20);
        CALL_STD(fn, device);
        device = (void *)self->input;
        if (device != NULL) {
            uint32_t fn = *(uint32_t *)(*(uint32_t *)device + 0x8);
            CALL_STD(fn, device);
            self->input = 0;
        }
    }
    self->ready = 0;
    self->has_state = 0;
    self->input = 0;
    return 0;
}
