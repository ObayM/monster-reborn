#include "../types/dialogs.h"

/* lets the scene draw it while it fades, otherwise draws the buttons and the text on top of the dialog */
GAME_FN(0x440470, THISCALL, uint32_t, ChoiceDialog_Draw, (ChoiceDialog *self, uint32_t target)) {
    uint32_t *vtable = *(uint32_t **)self;

    if (self->dialog.popup.fade != 0) {
        return CALL_THIS(vtable[0x34 / 4], self, target);
    }

    CALL_THIS(vtable[0x30 / 4], self, target, self->dialog.popup.x, self->dialog.popup.y, 0);

    if (self->count > 0) {
        SharedRef *buttons = (SharedRef *)self->buttons.first;
        for (int32_t i = 0; i < self->count; i++) {
            DialogButton *button = (DialogButton *)buttons[i].obj;
            VCALL(button, CONTROL_DRAW, target);
        }
    }

    return CALL(Dialog_DrawText, self, target);
}
