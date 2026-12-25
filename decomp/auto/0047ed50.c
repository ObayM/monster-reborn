#include "../types/card_album.h"
#include "../pictures.h"

/* draws the album's page arrows, the sparkle over the newest card and the page numbers */
GAME_FN(0x47ed50, THISCALL, uint32_t, CardAlbum_DrawDecorations, (CardAlbum *self, Surface *target)) {
    /* which extra picture the sparkle shows in each step of its 32 step cycle, 0 for none */
    int32_t tbl[32] = {
        0,0,0,0,0,0,0,0,
        2,2,0,1,0,1,0,1,
        1,0,1,0,1,0,1,0,
        2,2,2,2,0,2,1,2
    };
    int32_t anim[4];
    Layout *layout = &self->pictures;
    uint32_t list_object, target_vtbl, digits_picture, hover;
    int32_t entry, cycle, quotient, remainder, position, wave;
    int32_t *positions;
    int32_t next_time;

    next_time = self->sparkle_time + 1;
    self->sparkle_time = next_time;
    if ((uint8_t)next_time == 0x10) {
        uint32_t roll_a = CALL(Random_Next, ADDR(Rand_Twister));
        uint32_t roll_b = CALL(Random_Next, ADDR(Rand_Twister));
        self->sparkle_time = self->sparkle_time + (int32_t)(((roll_a & 3) << 8) + (roll_b & 0x7f));
    }
    cycle = self->sparkle_time;
    entry = 0;
    if ((cycle & 0xff) < 0x10) {
        int32_t step = ((cycle >> 1) & 0x7f) + ((((cycle + ((cycle >> 31) & 0xff)) >> 8) & 3) * 8);
        if (tbl[step] != 0) entry = tbl[step] + 0x12;
    }

    /* the entries of list_scene.txt are 8 bytes each, the second half holds the position */
    anim[0] = entry;
    anim[2] = entry;
    positions = FIELD(int32_t *, self, 0x384);
    list_object = FIELD(uint32_t, self, 0x3cc);
    position = positions[entry * 2 + 1];
    VCALL(list_object, 0, anim);
    VCALL(layout, 8, anim[0], -1);
    FIELD(int32_t *, layout, 0x28)[anim[0]] = 0;
    remainder = position % 1000;
    quotient = position / 1000;
    anim[3] = remainder;
    anim[1] = quotient;
    VCALL(target, 0xc, FIELD(uint32_t *, layout, 0x60)[anim[0] * 2 + 1], quotient, remainder, 0, 0, 0);

    if (anim[2] == 0) {
        anim[2] = 0xff;
        wave = EASE((int32_t)Game_FrameCount * 8 - 0x80);
        wave = (wave >> 9) + 0x80;
        if (wave <= 0xff) anim[2] = wave;
        anim[0] = 0x13;
        list_object = FIELD(uint32_t, layout, 0x50);
        VCALL(list_object, 0, anim);
        VCALL(layout, 8, anim[0], -1);
        FIELD(int32_t *, layout, 0x28)[anim[0]] = 0;
        VCALL(target, 0x18, FIELD(uint32_t *, layout, 0x60)[anim[0] * 2 + 1], anim[1], anim[3], anim[2], 0, 0, 0);
    }

    {
        int32_t pointed = self->pointed;
        anim[2] = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), 0xc);
        anim[0] = (pointed == -1) + 1;
    }
    list_object = FIELD(uint32_t, layout, 0x50);
    VCALL(list_object, 0, anim);
    VCALL(layout, 8, anim[0], -1);
    FIELD(int32_t *, layout, 0x28)[anim[0]] = 0;
    remainder = anim[2] % 1000;
    quotient = anim[2] / 1000;
    target_vtbl = *(uint32_t *)target;
    VCALL(target, 0xc, FIELD(uint32_t *, layout, 0x60)[anim[0] * 2 + 1], quotient, remainder, 0, 0, 0);

    if (self->pointed == 0x32 && self->page > 0) {
        int32_t pos = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), 0x2c);
        uint32_t mouse = (uint32_t)Mouse_Object;
        anim[1] = pos;
        hover = VCALL(mouse, 0xc);
        anim[0] = (int32_t)((hover & 0xff) + 5);
        list_object = FIELD(uint32_t, layout, 0x50);
        VCALL(list_object, 0, anim);
        VCALL(layout, 8, anim[0], -1);
        FIELD(int32_t *, layout, 0x28)[anim[0]] = 0;
        remainder = pos % 1000;
        quotient = anim[1] / 1000;
        target_vtbl = *(uint32_t *)target;
        anim[1] = (int32_t)target_vtbl;
        VCALL(target, 8, FIELD(uint32_t *, layout, 0x60)[anim[0] * 2 + 1], quotient, remainder, 0, 0, 0);
    }

    if (self->pointed == 0x33 && self->page < self->page_count - 1) {
        int32_t pos = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), 0x3c);
        uint32_t mouse = (uint32_t)Mouse_Object;
        anim[1] = pos;
        hover = VCALL(mouse, 0xc);
        anim[0] = (int32_t)((hover & 0xff) + 7);
        list_object = FIELD(uint32_t, layout, 0x50);
        VCALL(list_object, 0, anim);
        VCALL(layout, 8, anim[0], -1);
        FIELD(int32_t *, layout, 0x28)[anim[0]] = 0;
        remainder = pos % 1000;
        quotient = anim[1] / 1000;
        target_vtbl = *(uint32_t *)target;
        anim[1] = (int32_t)target_vtbl;
        VCALL(target, 8, FIELD(uint32_t *, layout, 0x60)[anim[0] * 2 + 1], quotient, remainder, 0, 0, 0);
    }

    /* the strip of digit pictures for the two numbers, then the page and the card count */
    anim[0] = 3;
    list_object = FIELD(uint32_t, layout, 0x50);
    VCALL(list_object, 0, anim);
    VCALL(layout, 8, anim[0], -1);
    FIELD(int32_t *, layout, 0x28)[anim[0]] = 0;
    digits_picture = FIELD(uint32_t *, layout, 0x60)[anim[0] * 2 + 1];
    self->digits.columns = 10;
    self->digits.glyphs = (Surface *)digits_picture;
    {
        int32_t page_pos = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), 0x1c);
        int32_t page = self->page;
        if (page < 0) page = self->previous_page;
        page++;
        CALL(NumberFont_DrawCentered, &self->digits, target, page_pos / 1000, page_pos % 1000, page, 0, 0);
    }
    {
        int32_t count_pos = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), 0x24);
        int32_t page_count = self->page_count;
        return CALL(NumberFont_DrawCentered, &self->digits, target, count_pos / 1000, count_pos % 1000, page_count, 0, 0);
    }
}
