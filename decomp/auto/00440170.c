#include "../types/dialogs.h"

/* clears the selection, then aims the mouse helper at the first button's position */
GAME_FN(0x440170, THISCALL, uint32_t, ChoiceDialog_PointAtButton, (ChoiceDialog *self)) {
    uint32_t *pos_x = (uint32_t *)((uint8_t *)guest_frame() + 4);
    uint32_t *pos_y = (uint32_t *)((uint8_t *)guest_frame() + 8);

    self->selected = 0;

    DialogButton *button = (DialogButton *)((SharedRef *)self->buttons.first)->obj;
    VCALL(button, CONTROL_GET_POSITION, pos_x, pos_y);

    return CALL(PointerGlide_Start, Pointer_Object,
                self->dialog.popup.x + *pos_x, self->dialog.popup.y + *pos_y);
}
