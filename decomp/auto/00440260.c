#include "../types/dialogs.h"

/* true while no button is still animating a press */
GAME_FN(0x440260, THISCALL, uint8_t, ChoiceDialog_IsIdle, (ChoiceDialog *self)) {
    int32_t count = self->count;
    if (count > 0) {
        SharedRef *refs = (SharedRef *)self->buttons.first;
        for (int32_t i = 0; i < count; i++) {
            DialogButton *button = (DialogButton *)refs[i].obj;
            if (button->press_time != 0)
                return 0;
        }
    }
    return 1;
}
