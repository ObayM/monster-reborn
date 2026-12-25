#include "../types/card_view.h"

/* marks the pile active, points it at a place of a player and snaps its picture there */
GAME_FN(0x43c550, THISCALL, uint32_t, Pile_SetPlace, (Pile *self, uint32_t player, uint32_t place, uint32_t face_up)) {
    CardSpot spot;

    self->active = 1;
    spot.word = 0;
    spot.player = player;
    spot.place = place;
    spot.face_up = face_up;
    CALL(CardView_MoveTo, self, &spot.word);
    return CALL(CardView_SnapToSpot, self);
}
