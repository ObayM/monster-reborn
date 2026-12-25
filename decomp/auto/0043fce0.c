#include "../types/dialogs.h"

/* forwards an argument to this object and, when a flag is clear, to two embedded subobjects */
GAME_FN(0x43fce0, THISCALL, uint32_t, YesNoDialog_Draw, (YesNoDialog *self, uint32_t arg)) {
    uint32_t result;

    CALL(Dialog_Draw, self, arg);

    if (self->dialog.popup.fade == 0) {
        VCALL(&self->yes, CONTROL_DRAW, arg);
        result = VCALL(&self->no, CONTROL_DRAW, arg);
    } else {
        result = self->dialog.popup.fade;
    }

    return result;
}
