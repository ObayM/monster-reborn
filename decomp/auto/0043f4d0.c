#include "../types/dialogs.h"

/* forwards the call to the ok button sub-object */
GAME_FN(0x43f4d0, THISCALL, uint32_t, OkDialog_HandleInput, (OkDialog *self, uint32_t arg)) {
    return VCALL(&self->ok, CONTROL_UPDATE);
}
