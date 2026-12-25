#include "../types/dialogs.h"
#include "../types/keys.h"

/* closes with the selected answer on cancel, otherwise follows the button the mouse is over */
GAME_FN(0x4401c0, THISCALL, uint32_t, ChoiceDialog_HandleInput, (ChoiceDialog *self, void *input)) {
    if (self->auto_answer >= 0) {
        uint32_t confirmed = CALL_THIS(*(uint32_t *)(*(uint32_t *)input + 0x34), input);
        if ((confirmed & 0xff) == 0)
            confirmed = CALL(Keys_IsPressed, Keys_Object, KEY_CANCEL);
        if ((confirmed & 0xff) != 0) {
            CALL_THIS(*(uint32_t *)(*(uint32_t *)input + 0x18), input);
            CALL(Popup_Close, self, self->auto_answer);
            return CALL(Sound_PlayMenu, 2);
        }
    }

    int32_t count = self->count;
    for (int32_t i = 0; i < count; i++) {
        DialogButton *button = (DialogButton *)((SharedRef *)self->buttons.first)[i].obj;
        VCALL(button, CONTROL_UPDATE);

        button = (DialogButton *)((SharedRef *)self->buttons.first)[i].obj;
        if (button->hover_time != 0)
            self->selected = i;

        count = self->count;
    }
    return (uint32_t)count;
}
