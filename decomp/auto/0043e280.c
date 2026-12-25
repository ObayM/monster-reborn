#include "../types/popup.h"

/* moves the open/close animation of a popup along, and closes it once the player has answered and it sits idle */
GAME_FN(0x43e280, THISCALL, void, Popup_UpdateFade, (Popup *self)) {
    if (self->fade != 0) {
        self->fade -= 0x20;
        if (self->fade == 0) {
            VCALL(self, POPUP_ON_OPENED);
        }
        if (self->fade <= -0x100) {
            VCALL(self, POPUP_ON_CLOSED);
            self->active = 0;
        }
    } else if (self->done) {
        if ((VCALL(self, POPUP_IS_IDLE) & 0xff) != 0) {
            CALL(Popup_Close, self, self->answer);
        }
    }
}
