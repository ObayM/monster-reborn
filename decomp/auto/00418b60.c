#include "../decomp.h"

/* per-frame update of a card flip/move animation: interpolates scale, angle, flip and position toward the target state */
GAME_FN(0x418b60, THISCALL, void, CardView_Update, (uint8_t *self)) {
    if (FIELD(uint8_t, self, 0x22) == 0) {
        uint32_t spot = FIELD(uint16_t, self, 0x24);
        uint64_t pos = CALL64(Place_GetScreenPos, spot & 1, (spot >> 1) & 0x1f, (spot >> 6) & 0xff);
        FIELD(uint32_t, self, 0x38) = (uint32_t)pos;
        FIELD(uint32_t, self, 0x3c) = (uint32_t)(pos >> 32);
    }

    if (FIELD(int32_t, self, 0x14) == 0x100) {
        /* arrived: snap to the target spot and take the resting angle from the new spot */
        uint32_t angle;
        FIELD(int32_t, self, 0x30) = FIELD(int32_t, self, 0x38);
        uint32_t spot = FIELD(uint16_t, self, 0x24);
        FIELD(int32_t, self, 0x34) = FIELD(int32_t, self, 0x3c);
        FIELD(uint16_t, self, 0x26) = (uint16_t)spot;
        if (FIELD(uint8_t, self, 0x21) != 0) {
            angle = 0;
        } else {
            uint32_t seat = (~(uint32_t)Duel_Seats) & 1;
            uint32_t player = (~spot) & 1;
            angle = (((spot >> 14) & 1) + (seat ^ player) * 2) << 7;
        }
        FIELD(uint32_t, self, 0x40) = angle;

        int32_t effect = FIELD(int32_t, self, 0x18);
        if (effect <= 0 || effect > 5) return;
        int32_t timer = FIELD(int32_t, self, 0x1c) - 16;
        FIELD(int32_t, self, 0x1c) = timer;
        if (timer != 0) return;
        FIELD(int32_t, self, 0x18) = 0;
        FIELD(int32_t, self, 0x1c) = 0;
        return;
    }

    int32_t progress = FIELD(int32_t, self, 0x14) + 0x20;
    FIELD(int32_t, self, 0x14) = progress;

    int32_t full_height = CardArt_FullHeight;
    int32_t mini_height = CardArt_MiniHeight;
    uint32_t old_spot = FIELD(uint16_t, self, 0x26);
    int32_t settled = 0;
    int32_t half_height = (full_height - (full_height >> 31)) >> 1;
    int32_t mini_scale = (int32_t)((uint32_t)mini_height << 16) / half_height;

    /* the card shrinks to mini size while it moves to or from a mini-sized place */
    if ((old_spot & 0x3e) == 0x16) {
        if ((FIELD(uint8_t, self, 0x24) & 0x3e) != 0x16) {
            int32_t step = (mini_scale - 0x10000) * progress;
            step = (step + ((step >> 31) & 0xff)) >> 8;
            FIELD(int32_t, self, 0x44) = step + 0x10000;
        } else {
            FIELD(uint32_t, self, 0x44) = 0x10000;
            settled = 1;
        }
    } else if ((FIELD(uint8_t, self, 0x24) & 0x3e) == 0x16) {
        int32_t step = (0x10000 - mini_scale) * progress;
        step = (step + ((step >> 31) & 0xff)) >> 8;
        FIELD(int32_t, self, 0x44) = step + mini_scale;
    } else {
        FIELD(uint32_t, self, 0x44) = 0x10000;
        settled = 1;
    }

    uint32_t seats = GAME_VAR(uint32_t, ADDR(Duel_Seats));
    uint32_t seat_mask = (~seats) & 0xffff;
    uint32_t new_spot = FIELD(uint16_t, self, 0x24);
    uint32_t new_angle, old_angle;
    old_angle = (((old_spot >> 14) & 1) + (((~old_spot) ^ seat_mask) & 1) * 2) << 7;
    new_angle = (((new_spot >> 14) & 1) + (((~new_spot) ^ seat_mask) & 1) * 2) << 7;
    if (FIELD(uint8_t, self, 0x21) != 0) {
        new_angle = 0;
        old_angle = 0;
    }
    uint32_t turn = new_angle ^ old_angle;
    int32_t half_progress = (progress - (progress >> 31)) >> 1;
    if (turn == 0) {
        FIELD(uint32_t, self, 0x40) = new_angle;
        settled++;
    } else if (turn == 0x100) {
        FIELD(uint32_t, self, 0x40) = (old_angle + (uint32_t)progress) & 0x1ff;
    } else if (((new_angle - old_angle) & 0x1ff) > 0x100) {
        FIELD(uint32_t, self, 0x40) = (old_angle - (uint32_t)half_progress) & 0x1ff;
    } else {
        FIELD(uint32_t, self, 0x40) = ((uint32_t)half_progress + old_angle) & 0x1ff;
    }

    uint32_t spot_now = FIELD(uint16_t, self, 0x24);
    if ((((old_spot ^ spot_now) >> 8) & 0x80) == 0) {
        settled++;
        FIELD(uint32_t, self, 0x48) = (new_spot >> 15) << 8;
    } else if ((spot_now & 0x8000) == 0) {
        FIELD(uint32_t, self, 0x48) = 0x100 - (uint32_t)progress;
    } else {
        FIELD(int32_t, self, 0x48) = progress;
    }

    int32_t from_x = FIELD(int32_t, self, 0x28);
    int32_t to_x = FIELD(int32_t, self, 0x38);
    if (from_x == to_x && FIELD(int32_t, self, 0x2c) == FIELD(int32_t, self, 0x3c)) {
        int32_t to_y = FIELD(int32_t, self, 0x3c);
        FIELD(int32_t, self, 0x30) = to_x;
        settled++;
        FIELD(int32_t, self, 0x34) = to_y;
    } else {
        int32_t to_y = FIELD(int32_t, self, 0x3c);
        int32_t table_index = (int32_t)(((uint32_t)half_progress - 0x80) & 0x1ff);
        /* easing table for the slide */
        int32_t slide = ((int32_t *)0xa52ee8)[table_index];
        FIELD(int32_t, self, 0x30) = (((to_x - from_x) * slide) >> 16) + from_x;
        int32_t from_y = FIELD(int32_t, self, 0x2c);
        FIELD(int32_t, self, 0x34) = (((to_y - from_y) * slide) >> 16) + from_y;
    }

    if (settled == 4) {
        FIELD(uint32_t, self, 0x14) = 0x100;
    }
}
