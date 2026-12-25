#include "../types/match.h"
#include "../pictures.h"

/* C does not define right shifts of negative numbers, so spell out the arithmetic shift. */
static int32_t Sar32(int32_t value, unsigned shift) {
    uint32_t bits = (uint32_t)value;
    if (value < 0) {
        return (int32_t)~((~bits) >> shift);
    }
    return (int32_t)(bits >> shift);
}

/* half of a size, rounded towards zero */
static int32_t half(int32_t value) {
    return (int32_t)((uint32_t)value + (value < 0)) >> 1;
}

/* a 24.8 number without its fraction, rounded towards zero */
static int32_t whole(int32_t value) {
    return Sar32((int32_t)((uint32_t)value + (value < 0 ? 255u : 0u)), 8);
}

/* Draws the match board and its result display. */
GAME_FN(0x444870, THISCALL, void, Match_DrawBoard,
        (MatchBanner *self, void *target, int32_t progress, int32_t alpha)) {
    int32_t height = (int32_t)ORIG_STACK(uint32_t, 0x14);
    int32_t width = (int32_t)ORIG_STACK(uint32_t, 0x1c);
    int32_t center_x = 400;
    int32_t center_y = 300;
    int32_t y_shift = 0;

    uint32_t first = CALL(ImageList_Get, &self->pictures, 0);
    PICTURE_SIZE(first, &width, &height);

    if (progress == 0) {
        y_shift = Sar32((int32_t)(0u - (256u - (uint32_t)alpha) * (uint32_t)height << 1), 8);
    } else if (progress > 0x80) {
        y_shift = progress - 0x80;
    } else if (progress >= 0x40) {
        /* shakes by up to 8 pixels either way */
        center_x = CALL(Random_Next, ADDR(Rand_Twister)) % 17u + 392;
        center_y = CALL(Random_Next, ADDR(Rand_Twister)) % 17u + 292;
    }

    /* the list gives each picture a place as x * 1000 + y */
    int32_t left_spot = FIELD(int32_t, self->pictures.list.names, 0x4c);
    int32_t left_index = 9;
    uint32_t left = picture(&self->pictures, &left_index);

    int32_t half_shift = half(y_shift);

    int32_t left_y = -half(height);
    left_y -= (left_spot % 1000);
    left_y += half_shift;
    left_y += center_y;

    int32_t left_x = (left_spot / 1000) - half(width);
    left_x += center_x;

    DRAW_FADED(target, left, left_x, left_y, alpha, 0, 0);

    int32_t right_spot = FIELD(int32_t, self->pictures.list.names, 0x54);
    int32_t right_index = 10;
    uint32_t right = picture(&self->pictures, &right_index);

    int32_t right_y = -half(height);
    right_y -= (right_spot % 1000);
    right_y += half_shift;
    right_y += center_y;

    int32_t right_x = (right_spot / 1000) - half(width);
    right_x += center_x;

    DRAW_FADED(target, right, right_x, right_y, alpha, 0, 0);

    int32_t board_index = 0;
    uint32_t board = picture(&self->pictures, &board_index);

    int32_t board_y = center_y + half_shift;
    VCALL(target, SURFACE_DRAW_ALIGNED, board, center_x, board_y, 0, alpha);

    if (progress == 0)
        return;

    uint32_t result = Match_Result;
    uint32_t result_index = result + 5u;

    int32_t measured_index = result_index;
    uint32_t plate = picture(&self->pictures, &measured_index);

    int32_t plate_width = (int32_t)ORIG_STACK(uint32_t, 0x28);
    int32_t plate_height = (int32_t)ORIG_STACK(uint32_t, 0x2c);
    PICTURE_SIZE(plate, &plate_width, &plate_height);

    /* the result comes in larger and settles at full size */
    uint32_t factor;
    if (progress < 0x40) {
        uint32_t angle = (((uint32_t)progress << 1) - 0x80u) & 0x1ffu;
        int32_t cosine = *(int32_t *)(ADDR(Math_Cosines) + angle * 4u);
        factor = 0x180u - (uint32_t)Sar32(cosine, 9);
    } else {
        factor = 0x100u;
    }

    uint32_t drawn_index = result_index;
    int32_t scaled[2] = { whole((int32_t)(factor * (uint32_t)plate_width)),
                          whole((int32_t)(factor * (uint32_t)plate_height)) };

    uint32_t result_picture = picture(&self->pictures, (int32_t *)&drawn_index);

    int32_t final_y = 300 - half(scaled[1]);
    final_y -= y_shift;
    int32_t final_x = 400 - half(scaled[0]);

    DRAW_FADED(target, result_picture, final_x, final_y, alpha, 0, scaled);
}
