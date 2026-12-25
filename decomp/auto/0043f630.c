#include "../types/dialogs.h"
#include "../types/keys.h"

/* Updates the OK dialog: positions its button, moves the pointer there on arrow keys, and finishes when pressed */
GAME_FN(0x43f630, THISCALL, void, OkDialog_Update, (OkDialog *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *p0 = (uint32_t *)(frame + 4);
    uint32_t *p1 = (uint32_t *)(frame + 8);

    CALL(Dialog_Update, self);
    if (self->dialog.popup.done) return;
    if (self->dialog.popup.fade) return;

    VCALL(&self->ok.control, CONTROL_SET_ORIGIN, self->dialog.popup.x, self->dialog.popup.y);

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) != 0 ||
        (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) != 0) {
        VCALL(&self->ok.control, CONTROL_GET_POSITION, p0, p1);
        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, self->dialog.popup.y,
                  self->dialog.popup.x + *p0, *p1 + self->dialog.popup.y);
        CALL(Sound_PlayMenu, 0);
    }

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
        CALL(DialogButton_Press, &self->ok);
    }

    if (self->ok.pressed) {
        self->dialog.popup.done = 1;
        self->dialog.popup.answer = 1;
        CALL(Sound_PlayMenu, 1);
    }
}
