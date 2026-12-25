#include "../types/dialogs.h"
#include "../types/keys.h"

/* lets the pointer glide to the card on the left or right when the direction keys are used */
GAME_FN(0x440900, THISCALL, void, PositionDialog_Update, (PositionDialog *self)) {
    Popup *popup = &self->dialog.popup;

    CALL(Dialog_Update, self);
    if (popup->done != 0)
        return;
    if (popup->fade != 0)
        return;

    int32_t x;
    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) != 0) {
        x = popup->x - 0x32;
    } else {
        if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) == 0)
            return;
        x = popup->x + 0x32;
    }
    int32_t y = popup->height / 2 - 0x32 + popup->y;
    CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, popup->y, x, y);
    CALL(Sound_PlayMenu, 0);
}
