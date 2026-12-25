#include "../types/dialogs.h"

/* moves the real pointer onto the first button, adding the window's own position */
GAME_FN(0x43faa0, THISCALL, uint32_t, Dialog_PointAtFirstButton, (OkDialog *self)) {
    uint32_t x, y;
    VCALL(&self->ok, CONTROL_GET_POSITION, &x, &y);
    return CALL(PointerGlide_Start, Pointer_Object, self->dialog.popup.x + x, self->dialog.popup.y + y);
}
