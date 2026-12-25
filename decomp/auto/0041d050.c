#include "../types/card_view.h"

/* true while anything is still moving: the card views first, then the four piles of each side */
GAME_FN(0x41d050, THISCALL, uint32_t, CardViews_AnyMoving, (CardViews *self)) {
    int side;
    if (CALL(CardViews_AnyCardMoving, self) & 0xff) {
        return 1;
    }
    for (side = 0; side < 2; side++) {
        SideViews *views = &self->side[side];
        if (VCALL(&views->deck, 0x04) & 0xff) return 1;
        if (VCALL(&views->fusion, 0x04) & 0xff) return 1;
        if (VCALL(&views->grave, 0x04) & 0xff) return 1;
        if (VCALL(&views->banished, 0x04) & 0xff) return 1;
    }
    return 0;
}
