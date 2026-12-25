#include "../types/card_view.h"
#include "../types/dialogs.h"

/* clears both card views' active flag */
GAME_FN(0x440800, THISCALL, uint8_t *, PositionDialog_ClearCardFlags, (PositionDialog *self)) {
    CardView *card = (CardView *)self->cards;
    uint8_t *flag = &card[0].active;
    for (int32_t i = 0; i < 2; i++) {
        *flag = 0;
        flag += sizeof(CardView);
    }
    return flag;
}
