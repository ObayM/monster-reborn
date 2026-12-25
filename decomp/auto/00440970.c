#include "../types/card_view.h"
#include "../types/dialogs.h"

/* once the dialog has faded in, puts both card views at their places under it */
GAME_FN(0x440970, THISCALL, void, PositionDialog_Draw, (PositionDialog *self, uint32_t arg)) {
    Popup *popup = &self->dialog.popup;

    CALL(Dialog_Draw, self, arg);
    if (popup->fade != 0)
        return;

    int32_t y = popup->height / 2 + popup->y - 0x32;
    for (int i = 0; i < 2; i++) {
        CardView *card = (CardView *)self->cards[i];
        int32_t x = popup->x + i * 0x64 - 0x32;
        card->to_y = y;
        card->target_fixed = 1;
        card->to_x = x;
        card->from_x = x;
        card->x = x;
        card->from_y = y;
        card->y = y;
    }
}
