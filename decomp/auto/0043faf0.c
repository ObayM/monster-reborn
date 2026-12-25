#include "../types/dialogs.h"
#include "../types/keys.h"

/* closes the dialog with answer 0 when the controller confirms or cancel is pressed, then updates both buttons */
GAME_FN(0x43faf0, THISCALL, uint32_t, YesNoDialog_HandleInput, (YesNoDialog *self, uint32_t *param)) {
    uint8_t pressed = (uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, param, 0), 0x34), param);
    if (pressed == 0) {
        pressed = (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CANCEL);
    }
    if (pressed != 0) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, param, 0), 0x18), param);
        CALL(Popup_Close, self, 0);
        CALL(Sound_PlayMenu, 2);
    }
    VCALL(&self->yes, CONTROL_UPDATE);
    return VCALL(&self->no, CONTROL_UPDATE);
}
