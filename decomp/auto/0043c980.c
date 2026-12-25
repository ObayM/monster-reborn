#include "../types/card_pile.h"

/* loads picture *slot of a list and notes it was used. The shared object may change the number first,
 * number is left for PICTURE_OF */
#define SELECT_PICTURE(list, slot, number) \
    { VCALL(FIELD(uint32_t, list, 0x50), 0x00, slot); } \
    uint32_t number = *(slot); \
    { \
        VCALL(list, 0x08, number, 0xffffffff); \
        FIELD(uint32_t *, list, 0x28)[number] = 0; \
    }
#define PICTURE_OF(list, number) FIELD(uint32_t, FIELD(uint32_t, list, 0x60), (number) * 8 + 4)

/* value >> shift, keeping the sign */
static int32_t Pile_ShiftDown(int32_t value, int shift)
{
    uint32_t bits = (uint32_t)value;
    if (value < 0) {
        return (int32_t)((bits >> shift) | (0xffffffffu << (32 - shift)));
    }
    return (int32_t)(bits >> shift);
}

/* draws a pile: its stack as thick as the card count, the card on top, and the count on two of the piles */
GAME_FN(0x43c980, THISCALL, void, Pile_Draw, (Pile *self, uint32_t arg)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *number_slot = (uint32_t *)(frame + 0x10);
    uint32_t *slot_out = (uint32_t *)(frame + 0x14);
    uint32_t *saved_slot = (uint32_t *)(frame + 0x18);
    uint32_t *height_slot = (uint32_t *)(frame + 0x1c);
    uint32_t *pile_x = (uint32_t *)(frame + 0x20);
    uint32_t *pile_y = (uint32_t *)(frame + 0x24);
    uint32_t *home_x_slot = (uint32_t *)(frame + 0x28);
    uint32_t *card_y_slot = (uint32_t *)(frame + 0x2c);
    /* source rectangles: the stack, and a picture drawn half transparent under it */
    uint32_t *stack_left = (uint32_t *)(frame + 0x30);
    uint32_t *stack_top = (uint32_t *)(frame + 0x34);
    uint32_t *stack_right = (uint32_t *)(frame + 0x38);
    uint32_t *stack_bottom = (uint32_t *)(frame + 0x3c);
    uint32_t *under_left = (uint32_t *)(frame + 0x40);
    uint32_t *under_top = (uint32_t *)(frame + 0x44);
    uint32_t *under_right = (uint32_t *)(frame + 0x48);
    uint32_t *under_bottom = (uint32_t *)(frame + 0x4c);
    uint32_t *target_slot = (uint32_t *)(frame + 0x54);

    uint32_t spot = self->spot;
    uint32_t stack_picture = (((uint8_t)spot & 0x3e) == 0x1c) ? 2 : 0;
    uint32_t player = spot & 1;
    uint32_t place = (spot >> 1) & 0x1f;

    *saved_slot = stack_picture;
    uint64_t home = CALL64(Place_GetZonePos, player, place, 0);
    uint32_t home_x = (uint32_t)home;
    uint32_t home_y = (uint32_t)(home >> 32);

    *pile_x = home_x;
    int32_t width = CardArt_MiniWidth;
    *pile_x = home_x - width / 2;
    int32_t height = CardArt_MiniHeight;
    *pile_y = home_y - height / 2;

    uint32_t pictures = (uint32_t)Pile_Pictures;
    uint32_t under = CALL(ImageList_Get, pictures, 1);
    *number_slot = stack_picture;
    *under_left = FIELD(uint32_t, under, 0x18);
    *under_top = FIELD(uint32_t, under, 0x1c);
    *under_right = FIELD(uint32_t, under, 0x20);
    *under_bottom = FIELD(uint32_t, under, 0x24);

    {
        SELECT_PICTURE(pictures, number_slot, number)
    }
    uint32_t number_again = *number_slot;
    uint32_t stack = PICTURE_OF(pictures, number_again);
    *stack_left = FIELD(uint32_t, stack, 0x18);
    *stack_top = FIELD(uint32_t, stack, 0x1c);
    *stack_right = FIELD(uint32_t, stack, 0x20);

    int32_t mode = self->mode;
    int32_t count = self->count;
    *stack_bottom = FIELD(uint32_t, stack, 0x24);
    *number_slot = count;

    if (mode == PILE_SHUFFLE) {
        self->spot &= 0x7fff;
        CALL(CardView_MoveTo, self, &self->spot);
        CALL(CardView_SnapToSpot, self);
        int32_t timer = self->timer;
        int32_t swing;
        if (timer < 0x40) {
            swing = 0x40 - timer;
        } else if (timer < 0x100) {
            return;
        } else {
            swing = timer - 0x100;
        }
        count = (int32_t)((uint32_t)swing * (uint32_t)count) / 64;
        *number_slot = count;
    }

    if (count == 0) {
        return;
    }

    /* how thick the pile is drawn, up to 10 */
    int32_t step = (count < 0x28) ? (count - 1) / 4 : 10;
    int32_t shrink = 10 - step;
    uint32_t target = 0;

    if ((int32_t)*pile_x > 0x190) {
        *stack_right = (int32_t)*stack_right / 2;
        *under_right -= shrink;
        *stack_bottom -= shrink;
        uint32_t bottom = *under_bottom - shrink;
        *under_bottom = bottom;
        *slot_out = 1;
        *under_top = bottom - step * 2;
        *stack_left += shrink;

        uint32_t list = (uint32_t)Pile_Pictures;
        SELECT_PICTURE(list, slot_out, under_number)

        target = *target_slot;

        VCALL(target, 0x10, PICTURE_OF(list, under_number), *pile_x, *under_top + *pile_y, 0x80, under_left, 0, 0);

        *target_slot = *saved_slot;
        list = (uint32_t)Pile_Pictures;
        SELECT_PICTURE(list, target_slot, stack_number)

        VCALL(target, 0x08, PICTURE_OF(list, stack_number), *pile_x, (int32_t)*pile_y - step, stack_left, 0, 0);
    } else {
        uint32_t right = *stack_right;
        *under_right -= shrink;
        *stack_bottom -= shrink;
        *stack_left = (int32_t)right / 2;
        *under_bottom -= shrink;
        *stack_right = right - shrink;
        *slot_out = 1;

        uint32_t list = (uint32_t)Pile_Pictures;
        { VCALL(FIELD(uint32_t, list, 0x50), 0x00, slot_out); }
        uint32_t under_number = *slot_out;
        {
            VCALL(list, 0x08, under_number, 0xffffffff);
            uint32_t *used = FIELD(uint32_t *, list, 0x28);
            target = *target_slot;
            used[under_number] = 0;
        }

        VCALL(target, 0x10, PICTURE_OF(list, under_number), *pile_x, *pile_y, 0x80, under_left, 0, 0);

        *target_slot = *saved_slot;
        list = (uint32_t)Pile_Pictures;
        SELECT_PICTURE(list, target_slot, stack_number)

        VCALL(target, 0x08, PICTURE_OF(list, stack_number), (int32_t)*pile_x - step, (int32_t)*pile_y - step, stack_left, 0, 0);
    }

    /* the top card sits on the pile, moved towards the middle of the table */
    uint32_t spot_now = self->spot;
    uint64_t home_now = CALL64(Place_GetZonePos, spot_now & 1, (spot_now >> 1) & 0x1f, 0);
    *home_x_slot = (uint32_t)home_now;
    int32_t card_x = (int32_t)(uint32_t)home_now;
    int32_t card_y = (int32_t)(uint32_t)(home_now >> 32) - step;
    card_x += (card_x >= 0x190) ? step : -step;

    *card_y_slot = card_y;
    FIELD(int32_t, self, 0x3c) = card_y;
    FIELD(int32_t, self, 0x38) = card_x;
    int32_t to_y = FIELD(int32_t, self, 0x3c);
    self->x = card_x;
    FIELD(int32_t, self, 0x30) = card_x;
    FIELD(int32_t, self, 0x34) = to_y;
    int32_t mode_now = self->mode;
    FIELD(uint8_t, self, 0x22) = 1;
    self->y = to_y;

    if (mode_now == PILE_NEW_TOP) {
        /* the arriving card swings out to the side and back: under the top card in the first half, over it after */
        int32_t card_height = CardArt_MiniHeight;
        int32_t card_width = CardArt_MiniWidth;
        *height_slot = card_height;
        int32_t timer = self->timer;
        *saved_slot = card_width;

        int32_t lean = (timer < 0x80) ? timer : (0x100 - timer);
        int32_t offset = Pile_ShiftDown((int32_t)((uint32_t)lean * (uint32_t)card_width), 7);
        *target_slot = offset;
        if (card_x < 0x190) {
            offset = -offset;
            *target_slot = offset;
        }

        int second_half = timer >= 0x80;
        if (second_half) {
            CALL(CardView_Draw, self, target);
        }

        uint32_t list = (uint32_t)CardArt_MiniList;
        *slot_out = self->new_top;
        SELECT_PICTURE(list, slot_out, number)

        uint8_t seats = Duel_Seats;
        uint32_t turned = (~seats & 1) ^ (~self->spot & 1);
        int32_t y = (int32_t)*card_y_slot - card_height / 2 - offset / 4;
        int32_t x = card_x - card_width / 2 - offset;
        CALL(Sprite_DrawRotated, target, PICTURE_OF(list, number), x, y, turned * 180, 0x10000);

        if (!second_half) {
            CALL(CardView_Draw, self, target);
        }
    } else if (mode_now == PILE_FLIP) {
        if ((int32_t)*number_slot > 1) {
            int32_t card_height = CardArt_MiniHeight;
            int32_t card_width = CardArt_MiniWidth;
            *height_slot = card_height;
            *saved_slot = card_width;
            *target_slot = 0;

            uint32_t list = (uint32_t)CardArt_MiniList;
            SELECT_PICTURE(list, target_slot, number)

            uint8_t seats = Duel_Seats;
            uint32_t turned = (~seats & 1) ^ (~self->spot & 1);
            int32_t y = (int32_t)*card_y_slot - card_height / 2;
            int32_t x = card_x - card_width / 2;
            CALL(Sprite_DrawRotated, target, PICTURE_OF(list, number), x, y, turned * 180, 0x10000);
        }
        CALL(CardView_Draw, self, target);
    } else {
        CALL(CardView_Draw, self, target);
    }

    uint16_t where = self->spot & 0x3e;
    if (where == 0x1c || where == 0x1a) {
        uint32_t font = (uint32_t)NumberFont_Pictures;
        int32_t card_height = CardArt_MiniHeight;
        int32_t card_width = CardArt_MiniWidth;

        *card_y_slot = card_height;
        *target_slot = 0;
        SELECT_PICTURE(font, target_slot, number)

        /* the pile carries its own NumberFont */
        self->number_digits = PICTURE_OF(font, number);
        int32_t columns = FIELD(int32_t, FIELD(uint32_t, font, 8), 4);
        self->number_width = columns;
        if (columns == 0) {
            columns = 10;
        }
        self->number_width = columns;

        int32_t y = card_height + (int32_t)*pile_y;
        int32_t x = card_width / 2 + (int32_t)*pile_x + 7;
        CALL(NumberFont_Draw, &self->number_vtbl, target, x, y, *number_slot, 0, 7);
    }
}
