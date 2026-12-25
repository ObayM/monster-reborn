#include "../types/dialogs.h"
#include "../types/keys.h"

/* while the dialog is open, the left and right keys slide the pointer 50 pixels between the two coins */
GAME_FN(0x440f80, THISCALL, void, CoinDialog_Update, (CoinDialog *self)) {
    CALL(Dialog_Update, self);
    if (self->dialog.popup.done) {
        self->chosen_time++;
        return;
    }
    if (self->dialog.popup.fade != 0) {
        return;
    }
    uint32_t x;
    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT) != 0) {
        x = self->dialog.popup.x - 0x32;
    } else {
        if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT) == 0) {
            return;
        }
        x = self->dialog.popup.x + 0x32;
    }
    uint32_t y = (uint32_t)(self->dialog.popup.height / 2) + self->dialog.popup.y - 0x19;
    CALL(PointerGlide_StartIfKeysUsed, Pointer_Object, self->dialog.popup.y, x, y);
    CALL(Sound_PlayMenu, 0);
}
