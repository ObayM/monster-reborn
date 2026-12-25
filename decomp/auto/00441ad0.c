#include "../types/dialogs.h"

/* Closes the dialog once it has been answered, the table is idle and a tribute has been chosen. */
GAME_FN(0x441ad0, THISCALL, void, RitualDialog_Update, (RitualDialog *self)) {
    CALL(Dialog_Update, self);
    if (self->dialog.popup.done == 0 && self->dialog.popup.fade == 0 &&
        CALL(CardViews_IsBusy) == 0 && CALL_STD(AT_Ritual_ClickTribute) != 0) {
        CALL(Popup_Close, self, 0);
    }
}
