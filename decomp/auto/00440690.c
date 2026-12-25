#include "../types/card_view.h"

/* constructs one of the dialog's card views with no card in it */
GAME_FN(0x440690, THISCALL, uint32_t, PositionDialog_ConstructCard, (CardView *self)) {
    return CALL(CardView_Construct, self, -1);
}
