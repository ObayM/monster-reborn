#include "../types/dialogs.h"

/* moves the real mouse pointer to the middle of the coin window's left edge */
GAME_FN(0x440d40, THISCALL, uint32_t, CoinDialog_ShowPointer, (CoinDialog *self)) {
    Popup *popup = &self->dialog.popup;
    int32_t height = popup->height;
    int32_t x = popup->x;
    int32_t y = popup->y;
    int32_t half = height / 2;
    return CALL(PointerGlide_Start, Pointer_Object, x - 0x32, half + y - 0x19);
}
