#include "../types/pad.h"

/* sets the pad's button count */
GAME_FN(0x548620, THISCALL, uint32_t, DirectPad_SetButtonCount, (DirectPad *self, uint32_t value)) {
    self->button_count = value;
    CALL(DirectPad_Release, self);
    return 0;
}
