#include "../decomp.h"

GAME_FN(0x441ad0, THISCALL, void, RitualDialog_Update, (void *self)) {
    CALL(Dialog_Update, self);
    if (FIELD(uint8_t, self, 0x19) == 0 && FIELD(uint32_t, self, 0x14) == 0) {
        if (CALL(CardViews_IsBusy) == 0) {
            if (CALL_STD(AT_Ritual_ClickTribute) != 0) {
                CALL(Popup_Close, self, 0);
            }
        }
    }
}
