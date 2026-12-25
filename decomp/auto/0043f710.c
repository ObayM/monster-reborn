#include "../types/dialogs.h"

/* draws the dialog, then the OK button once the window has finished opening */
GAME_FN(0x43f710, THISCALL, void, OkDialog_Draw, (OkDialog *self, uint32_t arg))
{
    CALL(Dialog_Draw, self, arg);
    if (self->dialog.popup.fade == 0)
        VCALL(&self->ok, CONTROL_DRAW, arg);
}
