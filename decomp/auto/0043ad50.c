#include "../types/duel_list.h"

/* the scroll bar is only dragged while the window itself is idle */
GAME_FN(0x43ad50, THISCALL, uint32_t, DuelList_Drag, (DuelList *self)) {
    int32_t fade = self->popup.fade;
    if (fade != 0)
        return fade & 0xffffff00u;

    if (self->popup.done)
        return VCALL(self, POPUP_HIT_TEST);

    VCALL(&self->scroll, 0x34);
    return CALL(Popup_Drag, self);
}
