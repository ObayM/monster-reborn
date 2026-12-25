#include "../types/card_view.h"
#include "../types/dialogs.h"

/* marks both cards as chosen and moves the mouse pointer onto the first one */
GAME_FN(0x4407c0, THISCALL, uint32_t, PositionDialog_ShowPointer, (PositionDialog *self)) {
    CardView *card = (CardView *)self->cards;
    card[0].active = 1;
    card[1].active = 1;

    return CALL(PointerGlide_Start, Pointer_Object,
                self->dialog.popup.x - 50,
                self->dialog.popup.height / 2 + self->dialog.popup.y - 50);
}
