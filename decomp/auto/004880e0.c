#include "../decomp.h"

/* Updates the fade, then the text style object while the fade is idle. */
GAME_FN(0x4880e0, THISCALL, void, Dialog_Update, (void *self)) {
    CALL(Popup_UpdateFade, self);
    if (FIELD(uint32_t, self, 0x14) != 0) {
        return;
    }
    void *style = (uint8_t *)self + 0x48;
    uint32_t *vtbl = *(uint32_t **)style;
    CALL_THIS(vtbl[4], style, 1);
}
