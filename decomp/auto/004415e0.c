#include "../decomp.h"

/* per-frame check: if flag at 0x19 and field 0x14 are clear and CardViews_IsBusy returns 0, call Popup_Close(0) when Discard_Step returns nonzero */
GAME_FN(0x4415e0, THISCALL, void, DiscardDialog_Update, (void *self)) {
    CALL(Dialog_Update, self);
    if (FIELD(uint8_t, self, 0x19) == 0 && FIELD(uint32_t, self, 0x14) == 0) {
        if (CALL(CardViews_IsBusy) == 0) {
            if (CALL(Discard_Step) != 0) {
                CALL(Popup_Close, self, 0);
            }
        }
    }
}
