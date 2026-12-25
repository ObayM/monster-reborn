#include "../types/dialogs.h"
#include "../types/keys.h"

/* places both buttons with the popup once it has faded in, and turns the left and right keys into a pointer glide onto them */
GAME_FN(0x43fb80, THISCALL, void, YesNoDialog_Update, (YesNoDialog *self)) {
    Popup *popup = &self->dialog.popup;

    CALL(Dialog_Update, self);

    if (popup->done != 0) {
        return;
    }
    if (popup->fade != 0) {
        return;
    }

    VCALL(&self->yes, CONTROL_SET_ORIGIN, popup->x, popup->y);
    VCALL(&self->no, CONTROL_SET_ORIGIN, popup->x, popup->y);

    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) != 0) {
        uint32_t *offset_x = (uint32_t *)((uint8_t *)guest_frame() + 4);
        uint32_t *offset_y = (uint32_t *)((uint8_t *)guest_frame() + 8);

        VCALL(&self->yes, CONTROL_GET_POSITION, offset_x, offset_y);

        uint32_t x = popup->x + *offset_x;
        uint32_t y = *offset_y + popup->y;

        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, 0, x, y);
        CALL(Sound_PlayMenu, 0);
    } else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) != 0) {
        uint32_t *offset_x = (uint32_t *)((uint8_t *)guest_frame() + 4);
        uint32_t *offset_y = (uint32_t *)((uint8_t *)guest_frame() + 8);

        VCALL(&self->no, CONTROL_GET_POSITION, offset_y, offset_x);

        uint32_t x = popup->x + *offset_y;
        uint32_t y = *offset_x + popup->y;

        CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, 0, x, y);
        CALL(Sound_PlayMenu, 0);
    }

    /* the button the pointer rests on takes the confirm key, yes otherwise */
    if (self->no.hover_time == 0) {
        if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
            CALL(DialogButton_Press, &self->yes);
        }
    }
    if (self->no.hover_time != 0) {
        if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0) {
            CALL(DialogButton_Press, &self->no);
        }
    }

    if (self->yes.pressed != 0) {
        popup->done = 1;
        popup->answer = 1;
        CALL(Sound_PlayMenu, 1);
        return;
    }

    if (self->no.pressed != 0) {
        popup->answer = 0;
        popup->done = 1;
        CALL(Sound_PlayMenu, 1);
    }
}
