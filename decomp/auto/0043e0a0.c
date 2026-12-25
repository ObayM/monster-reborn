#include "../types/popup.h"

/* records the answer and starts closing the window */
GAME_FN(0x43e0a0, THISCALL, uint32_t, Popup_Close, (Popup *self, uint32_t value)) {
    self->fade = -1;
    self->answer = value;
    CALL(Dialog_SetAnswer, value);
    return VCALL(self, POPUP_ON_CLOSING);
}
