/* A card on screen during a duel */
#include "../types/card_view.h"

/* sets a boolean flag byte */
GAME_FN(0x4182d0, CDECLCALL, void, CardView_EnableHoverGlow, (void)) {
    CardView_HoverGlow = 1;
}

/* constructor for a card view: empty picture references, shared number font and icon list, start pose */
GAME_FN(0x4182e0, THISCALL, uint32_t, CardView_Construct, (CardView *self, int32_t card_id)) {
    CALL(ScreenObject_Construct, self, 1);
    CardArt *art = &self->art;
    CALL(CardArt_ConstructBase, art);
    art->card = -1;
    art->field_turned[0].obj = NULL;
    art->field_turned[0].vtbl = ADDR(CardPictureRef_Vtable);
    art->field_turned[0].prev = NULL;
    art->field_turned[0].next = NULL;
    CALL(SharedRef_InitCardPicture, &art->field_turned[1], 0, 0);
    CALL(SharedRef_InitCardPicture, &art->field_turned[2], 0, 0);
    CALL(SharedRef_InitCardPicture, &art->hand, 0, 0);
    CALL(SharedRef_InitCardPicture, &art->hand_turned, 0, 0);

    self->number_vtbl = ADDR(NumberFont_Vtable);
    if (NumberFont_Users++ == 0) {
        Layout *font = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (font != NULL) {
            CALL(ImageList_Construct, font);
            uint8_t alloc_byte = ORIG_STACK(uint8_t, 0xe);
            CALL(Vector_ConstructWithAlloc, &font->name, &alloc_byte);
            font->list.vtbl = ADDR(Layout_Vtable);
        }
        NumberFont_Pictures = font;
        CALL(ImageList_LoadGameFile, font, STR(0x5eb7d4, "duel/font/number.txt"));
    }
    self->number_digits = 0;
    self->number_width = 10;
    self->vtbl = ADDR(CardView_Vtable);

    if (CardView_Refs++ == 0) {
        CardArt *backs = (CardArt *)CALL(Mem_Alloc, sizeof(CardArt));
        if (backs != NULL) {
            CALL(CardArt_ConstructBase, backs);
            backs->card = 0;
            CALL(SharedRef_InitCardPicture, &backs->field_turned[0], 0, 0);
            CALL(SharedRef_InitCardPicture, &backs->field_turned[1], 0, 0);
            CALL(SharedRef_InitCardPicture, &backs->field_turned[2], 0, 0);
            CALL(SharedRef_InitCardPicture, &backs->hand, 0, 0);
            CALL(SharedRef_InitCardPicture, &backs->hand_turned, 0, 0);
        }
        CardView_BackPictures = (uint32_t)backs;

        Layout *icons = (Layout *)CALL(Mem_Alloc, sizeof(Layout));
        if (icons != NULL) {
            CALL(ImageList_ConstructBase, icons);
            CALL(Vector_Construct, &icons->list.images);
            icons->list.vtbl = ADDR(ImageList_Vtable);
            icons->list.has_load_options = 0;
            icons->list.load_option_c = 0;
            icons->list.load_option_b = 0;
            icons->list.load_option_a = 0;
            uint8_t alloc_byte = ORIG_STACK(uint8_t, 0xf);
            CALL(Vector_ConstructWithAlloc, &icons->name, &alloc_byte);
            icons->list.vtbl = ADDR(Layout_Vtable);
        }
        CardView_Icons = icons;
        CALL(ImageList_LoadGameFile, icons, STR(0x5eb870, "duel/card/card.txt"));
    }

    self->x = 0;
    self->y = 0;
    self->visible = 1;
    self->upright = 0;
    self->target_fixed = 0;
    self->move_progress = 0;
    self->effect = 0;
    self->effect_timer = 0;
    self->from_x = 0;
    self->from_y = 0;
    self->angle = 0;
    self->scale = 0x10000;
    self->face = 0;
    CALL(CardView_SetCardId, self, card_id);
    self->layer = 0x100;
    return (uint32_t)self;
}

/* still moving until the card has arrived and no effect is playing on it */
GAME_FN(0x4188b0, THISCALL, uint32_t, CardView_IsMoving, (CardView *self)) {
    if (self->move_progress == 0x100 && self->effect == 0)
        return 0;
    return 1;
}

GAME_DELETE(0x4188d0, CardView_Delete, CardView_Destruct)

/* destructor: resets vtables, releases shared refcounted statics, destroys members and base */
GAME_FN(0x4188f0, THISCALL, uint32_t, CardView_Destruct, (CardView *self)) {
    uint32_t pictures;

    self->vtbl = ADDR(CardView_Vtable);
    if (--CardView_Refs == 0) {
        pictures = CardView_BackPictures;
        if (pictures != 0) {
            CALL(CardArt_Destruct, pictures);
            CALL(Mem_Free, pictures);
            CardView_BackPictures = 0;
        }
        if (CardView_Icons != NULL) {
            VCALL(CardView_Icons, IMAGELIST_DELETE, 1);
            CardView_Icons = NULL;
        }
    }
    self->number_vtbl = ADDR(NumberFont_Vtable);
    if (--NumberFont_Users == 0) {
        if (NumberFont_Pictures != NULL) {
            VCALL(NumberFont_Pictures, IMAGELIST_DELETE, 1);
            NumberFont_Pictures = NULL;
        }
    }
    CALL(CardArt_Destruct, &self->art);
    return CALL(ScreenObject_Destruct, self);
}

/* Returns the index that place numbers 1 to 4 and 6 to 9 were folded into. */
GAME_FN(0x4189d0, THISCALL, uint32_t, CardView_MoveTo, (CardView *self, uint16_t *src)) {
    self->from_x = self->x;
    self->from_y = self->y;
    self->old_spot.word = self->spot.word;
    self->target_fixed = 0;
    uint16_t word = *src;
    self->move_progress = 0;
    self->spot.word = word;
    uint32_t place = (word >> 1) & 0x1f;
    if (place >= 1 && place <= 4) {
        self->spot.word = (uint16_t)(((place % 5) & 0xff) << 6 | (word & 0xc001));
        return place / 5;
    }
    if (place >= 6 && place <= 9) {
        self->spot.word = (uint16_t)((((place % 5) & 0xff) << 6) | (word & 0xc00b) | 0xa);
        return place / 5;
    }
    return place;
}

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

/* Stores the card's id and, for a real card, copies its attack and defense. */
GAME_FN(0x418b10, THISCALL, void, CardView_SetCardId, (CardView *self, int32_t id)) {
    self->card = id;
    CALL(CardArt_SetCard, &self->art, id);
    if (id > 0) {
        self->attack = CALL(Card_Attack, id) & 0xffff;
        self->defense = CALL(Card_Defense, id) & 0xffff;
    }
}

/* Copies this card's packed spot into *out. */
GAME_FN(0x418b50, THISCALL, uint16_t *, CardView_GetSpot, (CardView *self, uint16_t *out)) {
    *out = self->spot.word;
    return out;
}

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
