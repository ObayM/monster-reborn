#include "../types/card_view.h"

/* Snaps the card view to its spot: takes the spot's screen position into x/y and from_x/from_y,
 * works out the angle from the seat and whether the card lies sideways, and sets move progress and face. */
GAME_FN(0x418a80, THISCALL, void, CardView_SnapToSpot, (CardView *self)) {
    uint32_t spot = self->spot.word;
    uint64_t pos = CALL64(Place_GetScreenPos, spot & 1, (spot >> 1) & 0x1f, (spot >> 6) & 0xff);
    uint32_t pos_x = (uint32_t)pos;
    uint32_t pos_y = (uint32_t)(pos >> 32);
    self->x = pos_x;
    self->from_x = pos_x;
    self->y = pos_y;
    self->from_y = pos_y;
    uint32_t angle;
    if (self->upright == 0) {
        uint32_t spot = self->spot.word;
        uint32_t screen_player = (uint8_t)~Duel_Seats & 1;
        uint32_t card_player = ~spot & 1;
        angle = ((spot >> 14 & 1) + (screen_player ^ card_player) * 2) << 7;
    } else {
        angle = 0;
    }
    self->angle = angle;
    uint16_t new_spot = self->spot.word;
    self->move_progress = 0x100;
    self->old_spot.word = new_spot;
    self->face = (uint32_t)new_spot >> 15 << 8;
}
