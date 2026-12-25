#include "../types/pad.h"

/* sets which device the pad uses */
GAME_FN(0x548640, THISCALL, uint32_t, DirectPad_SetDevice, (DirectPad *self, uint32_t value)) {
    self->device = value;
    CALL(DirectPad_Release, self);
    return 0;
}
