#include "../types/dialogs.h"
#include "../types/keys.h"

/* moves the choice cursor with up and down, and answers when a highlighted button is confirmed */
GAME_FN(0x4402a0, THISCALL, void, ChoiceDialog_Update, (ChoiceDialog *self)) {
    int32_t i;

    CALL(Popup_UpdateFade, self);

    if (self->dialog.popup.done != 0) {
        return;
    }
    if (self->dialog.popup.fade != 0) {
        return;
    }

    /* the text style object embedded at 0x48, its layout is not worked out */
    uint32_t style_vtable = FIELD(uint32_t, self, 0x48);
    CALL_THIS(*(uint32_t *)(style_vtable + 0x10), (uint8_t *)self + 0x48, 0xffffffff);

    for (i = 0; i < self->count; i++) {
        DialogButton *button = (DialogButton *)((SharedRef *)self->buttons.first)[i].obj;
        VCALL(button, CONTROL_SET_ORIGIN, self->dialog.popup.x, self->dialog.popup.y);
    }

    uint8_t *frame = (uint8_t *)guest_frame();

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_UP) != 0) {
        int32_t selected = self->selected;

        if (selected > 0) {
            selected--;
        }
        self->selected = selected;

        DialogButton *button = (DialogButton *)((SharedRef *)self->buttons.first)[selected].obj;
        VCALL(button, CONTROL_GET_POSITION, frame + 0x10, frame + 0x14);

        uint32_t x = self->dialog.popup.x + *(uint32_t *)(frame + 0x10);
        uint32_t y = self->dialog.popup.y + *(uint32_t *)(frame + 0x14);
        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, 0, x, y);
        CALL(Sound_PlayMenu, 0);
    } else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_DOWN) != 0) {
        int32_t selected = self->selected;

        if (selected < self->count - 1) {
            selected++;
        }
        self->selected = selected;

        DialogButton *button = (DialogButton *)((SharedRef *)self->buttons.first)[selected].obj;
        VCALL(button, CONTROL_GET_POSITION, frame + 0x14, frame + 0x10);

        uint32_t x = self->dialog.popup.x + *(uint32_t *)(frame + 0x14);
        uint32_t y = self->dialog.popup.y + *(uint32_t *)(frame + 0x10);
        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, 0, x, y);
        CALL(Sound_PlayMenu, 0);
    }

    for (i = 0; i < self->count; i++) {
        DialogButton *button = (DialogButton *)((SharedRef *)self->buttons.first)[i].obj;

        if (button->hover_time != 0) {
            if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
                button = (DialogButton *)((SharedRef *)self->buttons.first)[i].obj;
                CALL(DialogButton_Press, button);
                break;
            }
        }
    }

    for (i = 0; i < self->count; i++) {
        DialogButton *button = (DialogButton *)((SharedRef *)self->buttons.first)[i].obj;

        if (button->pressed != 0) {
            self->dialog.popup.done = 1;
            self->dialog.popup.answer = i;
            CALL(Sound_PlayMenu, 1);
        }
    }
}
