#include "../types/card_view.h"

/* value / 256 the way the compiler wrote it */
static int32_t over_256(int32_t value)
{
    return (value + ((value >> 31) & 0xff)) >> 8;
}

/* a card faces the player it belongs to and lies sideways in defense. 0x200 is a full turn */
static uint32_t resting_angle(uint32_t spot, uint32_t seat_mask)
{
    return (((spot >> 14) & 1) + ((~spot ^ seat_mask) & 1) * 2) << 7;
}

/* moves a card view one step: size, angle, face and position go towards where it is headed */
GAME_FN(0x418b60, THISCALL, void, CardView_Update, (CardView *self)) {
    if (!self->target_fixed) {
        uint32_t spot = self->spot.word;
        uint64_t pos = CALL64(Place_GetScreenPos, spot & 1, (spot >> 1) & 0x1f, (spot >> 6) & 0xff);
        self->to_x = (uint32_t)pos;
        self->to_y = (uint32_t)(pos >> 32);
    }

    if (self->move_progress == 0x100) {
        self->x = self->to_x;
        uint32_t spot = self->spot.word;
        self->y = self->to_y;
        self->old_spot.word = spot;
        uint32_t angle = 0;
        if (!self->upright) {
            uint32_t seat = (~(uint32_t)Duel_Seats) & 1;
            uint32_t player = (~spot) & 1;
            angle = (((spot >> 14) & 1) + (seat ^ player) * 2) << 7;
        }
        self->angle = angle;

        int32_t effect = self->effect;
        if (effect <= 0 || effect > 5) return;
        int32_t timer = self->effect_timer - 16;
        self->effect_timer = timer;
        if (timer != 0) return;
        self->effect = 0;
        self->effect_timer = 0;
        return;
    }

    int32_t progress = self->move_progress + 0x20;
    self->move_progress = progress;

    int32_t full_height = CardArt_FullHeight;
    int32_t mini_height = CardArt_MiniHeight;
    uint32_t old_spot = self->old_spot.word;
    int32_t settled = 0;
    int32_t half_height = (full_height - (full_height >> 31)) >> 1;
    int32_t mini_scale = (int32_t)((uint32_t)mini_height << 16) / half_height;

    /* the card shrinks to mini size while it moves to or from a mini-sized place */
    if ((old_spot & 0x3e) == 0x16) {
        if ((self->spot.word & 0x3e) != 0x16) {
            int32_t step = over_256((mini_scale - 0x10000) * progress);
            self->scale = step + 0x10000;
        } else {
            self->scale = 0x10000;
            settled = 1;
        }
    } else if ((self->spot.word & 0x3e) == 0x16) {
        int32_t step = over_256((0x10000 - mini_scale) * progress);
        self->scale = step + mini_scale;
    } else {
        self->scale = 0x10000;
        settled = 1;
    }

    uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
    uint32_t seat_mask = (~seats) & 0xffff;
    uint32_t new_spot = self->spot.word;
    uint32_t old_angle = resting_angle(old_spot, seat_mask);
    uint32_t new_angle = resting_angle(new_spot, seat_mask);
    if (self->upright) {
        new_angle = 0;
        old_angle = 0;
    }
    uint32_t turn = new_angle ^ old_angle;
    int32_t half_progress = (progress - (progress >> 31)) >> 1;
    if (turn == 0) {
        self->angle = new_angle;
        settled++;
    } else if (turn == 0x100) {
        self->angle = (old_angle + progress) & 0x1ff;
    } else if (((new_angle - old_angle) & 0x1ff) > 0x100) {
        self->angle = (old_angle - half_progress) & 0x1ff;
    } else {
        self->angle = (half_progress + old_angle) & 0x1ff;
    }

    uint32_t spot_now = self->spot.word;
    if ((((old_spot ^ spot_now) >> 8) & 0x80) == 0) {
        settled++;
        self->face = (new_spot >> 15) << 8;
    } else if ((spot_now & 0x8000) == 0) {
        self->face = 0x100 - progress;
    } else {
        self->face = progress;
    }

    int32_t from_x = self->from_x;
    int32_t to_x = self->to_x;
    if (from_x == to_x && self->from_y == self->to_y) {
        int32_t to_y = self->to_y;
        self->x = to_x;
        settled++;
        self->y = to_y;
    } else {
        int32_t to_y = self->to_y;
        int32_t slide = Math_Cosines[(half_progress - 0x80) & 0x1ff];
        self->x = (((to_x - from_x) * slide) >> 16) + from_x;
        int32_t from_y = self->from_y;
        self->y = (((to_y - from_y) * slide) >> 16) + from_y;
    }

    if (settled == 4) self->move_progress = 0x100;
}
