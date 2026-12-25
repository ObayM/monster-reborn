#include "../types/asset_list.h"
#include "../types/janken.h"
#include "../pictures.h"
#include "../types/surface.h"

/* has picture *number loaded, marks it as just used and returns it */
static uint32_t Get_Picture(Janken *self, uint32_t *number) {
    Layout *pictures = &self->pictures;
    VCALL(pictures->list.ref.obj, 0, number);
    uint32_t i = *number;
    VCALL(pictures, ASSETLIST_USE, i, 0xffffffff);
    FIELD(int32_t *, pictures, 0x28)[i] = 0;
    return (uint32_t)((OwnedPtr *)pictures->list.images.first)[i].ptr;
}

/* draws the rock paper scissors screen: the two rows of hands, their decorations and the player names */
GAME_FN(0x45e9f0, THISCALL, void, Janken_DrawBorders, (Janken *self, uint8_t *target)) {
    uint32_t *number = (uint32_t *)((uint8_t *)guest_frame() + 0x18);
    int32_t offset = 0;
    int32_t state = self->state;

    if (state == 3) {
        int32_t timer = self->timer;
        int32_t magnitude = timer < 0 ? -timer : timer;
        if (magnitude > 0x80)
            magnitude = 0x80;
        offset = (400 - self->card_width) / 2 * magnitude * 2;
    } else if (state > 3) {
        offset = (400 - self->card_width) / 2 << 8;
    }

    for (int32_t x = 0; x < 800; x += 200) {
        int32_t hand = (self->my_scroll + (x >= 400 ? -offset : offset)) / 0x300 % 6;
        *number = hand + 0x21;
        uint32_t picture = Get_Picture(self, number);
        VCALL(target, SURFACE_DRAW, picture, x, 0, 0, 0, 0);
        if (x == 0 || x == 600) {
            *number = 0x26 - hand;
            picture = Get_Picture(self, number);
            VCALL(target, SURFACE_DRAW, picture, x, self->upper_bottom, 0, 0, 0);
        }
    }

    for (int32_t x = 0; x < 800; x += 200) {
        int32_t hand = (self->their_scroll + (x < 400 ? -offset : offset)) / 0x300 % 6;
        *number = hand + 0x21;
        uint32_t picture = Get_Picture(self, number);
        VCALL(target, SURFACE_DRAW, picture, x, self->lower_bottom, 0, 0, 0);
        if (x == 0 || x == 600) {
            *number = 0x26 - hand;
            picture = Get_Picture(self, number);
            VCALL(target, SURFACE_DRAW, picture, x, 300, 0, 0, 0);
        }
    }

    static const uint32_t counter_offsets[4] = {0xc, 0x34, 0x4c, 0x24};
    static const uint32_t counter_numbers[4] = {1, 6, 9, 4};
    for (int32_t i = 0; i < 4; i++) {
        *number = counter_numbers[i];
        int32_t spot = FIELD(int32_t, self->pictures.list.names, counter_offsets[i]);
        uint32_t picture = Get_Picture(self, number);
        VCALL(target, 0x4c, picture, spot / 1000, spot % 1000, 0, 0, 0);
    }

    state = self->state;
    int32_t height = 0x100;
    if (state == 1) {
        height = (self->timer << 8) / 8 + 0x100;
        if (height < 0x100)
            height = 0x100;
    }
    if (state == 2) {
        height = 0x200 - (self->timer << 8) / 8;
        if (height < 0x100)
            height = 0x100;
    }
    if (state == 3) {
        int32_t timer = self->timer;
        int32_t magnitude = timer < 0 ? -timer : timer;
        if (magnitude > 0x80)
            magnitude = 0x80;
        height = (0x80 - magnitude) * 2;
    }

    if (state <= 3) {
        if (height == 0x200) {
            *number = 8;
            uint32_t picture = Get_Picture(self, number);
            VCALL(target, SURFACE_DRAW, picture, self->left, self->upper_bottom, 0, 0, 0);
        } else if (height > 0x100) {
            height -= 0x100;
            *number = 7;
            uint32_t picture = Get_Picture(self, number);
            VCALL(target, SURFACE_DRAW, picture, self->left, self->upper_bottom, 0, 0, 0);
            *number = 8;
            picture = Get_Picture(self, number);
            VCALL(target, 0x18, picture, self->left, self->upper_bottom, height, 0, 0, 0);
        } else if (height == 0x100) {
            *number = 7;
            uint32_t picture = Get_Picture(self, number);
            VCALL(target, SURFACE_DRAW, picture, self->left, self->upper_bottom, 0, 0, 0);
        } else if (height != 0) {
            *number = 7;
            uint32_t picture = Get_Picture(self, number);
            VCALL(target, 0x18, picture, self->left, self->upper_bottom, height, 0, 0, 0);
        }
    }

    if (CALL(Duel_IsNetGame)) {
        VCALL(target, SURFACE_DRAW_ALIGNED, (uint8_t *)self + 0x1e0, 400, 0x10, 0, 0x100);
        VCALL(target, SURFACE_DRAW_ALIGNED, (uint8_t *)self + 0x104, 400, 0x248, 0, 0x100);
    }
}
