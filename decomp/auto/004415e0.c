#include "../types/dialogs.h"

/* closes the dialog with answer 0 once its fade is over, nothing else is animating and Discard_Step reports it is done */
GAME_FN(0x4415e0, THISCALL, void, DiscardDialog_Update, (DiscardDialog *self)) {
    CALL(Dialog_Update, self);
    if (self->dialog.popup.done == 0 && self->dialog.popup.fade == 0) {
        if (CALL(CardViews_IsBusy) == 0 && CALL(Discard_Step) != 0) {
            CALL(Popup_Close, self, 0);
        }
    }
}
