/* Drawing a card and the marks on it */
#include "../types/asset_list.h"
#include "../types/card_view.h"
#include "../types/duel.h"
#include "../types/number_font.h"
#include "../pictures.h"

/* is the point on the card? */
GAME_FN(0x418e10, THISCALL, uint8_t, CardView_Contains, (CardView *self, int x, int y))
{
    int w, h;
    if ((uint8_t)VCALL(self, CARDVIEW_IS_MOVING)) return 0;

    uint32_t pictures = self->face >= 0x80 ? (uint32_t)&self->art : CardView_BackPictures;
    uint32_t picture = CALL_THIS(self->spot.place == 11 ? AT_CardArt_GetHandPicture : AT_CardArt_GetFieldPicture,
                                pictures, self->angle / 128 * 90);
    VCALL(picture, SURFACE_GET_SIZE, &w, &h);
    int cx = self->x, cy = self->y;
    return x >= cx - w / 2 && x < cx + w / 2 && y >= cy - h / 2 && y < cy + h / 2;
}

/* reads a virtual function of an object by its slot offset */
static uint32_t vtable_slot(uint32_t object, uint32_t slot) {
    uint32_t vtbl = FIELD(uint32_t, (uint8_t *)object, 0);
    return FIELD(uint32_t, (uint8_t *)vtbl, slot);
}

/* Math_Cosines: 1 is 0x10000, a full turn is 0x200 entries */
static int32_t cosine(uint32_t index) {
    return GAME_VAR(int32_t, ADDR(Math_Cosines) + index * 4);
}

/* the art to take the card face from: the shared back pictures while the card lies face down */
static uint32_t card_view_art(CardView *view) {
    if (view->face < 0x80)
        return CardView_BackPictures;
    return (uint32_t)&view->art;
}

/* draws the card through the target surface, rotated, scaled or flipped depending on its effect */
GAME_FN(0x418ef0, THISCALL, void, CardView_Draw, (CardView *view, uint32_t target)) {
    int32_t size[2];    /* size[1] width, size[0] height */
    int32_t draw[3];    /* draw[0] width, draw[1] height, draw[2] fade or the cosine */
    uint32_t image;

    if (!view->visible)
        return;

    int32_t y = view->y;
    int32_t x = view->x;

    if (view->effect == 5) {
        uint32_t art = card_view_art(view);
        int32_t angle = view->angle;
        uint32_t degrees = (angle + ((angle >> 31) & 0x7f)) >> 7;
        degrees *= 90;
        if (view->spot.place == PLACE_HAND)
            image = CALL(CardArt_GetHandPicture, art, degrees);
        else
            image = CALL(CardArt_GetFieldPicture, art, degrees);
        VCALL(image, SURFACE_GET_SIZE, &size[1], &size[0]);
        uint32_t spot = view->spot.word;
        if ((spot & 0x3e) == PLACE_HAND << 1) {
            /* the card flies to the hand, turned towards its owner */
            int32_t timer = view->effect_timer;
            uint32_t screen_center = GAME_VAR(uint32_t, 0x5db570);
            int32_t cos_turn = cosine((timer / 2 - 0x80) & 0x1ff);
            uint32_t flip = (((uint8_t)~Duel_Seats) & 1) ^ ((~spot) & 1);
            uint32_t towards = 1 - (flip << 1);

            draw[2] = cos_turn;
            towards *= cos_turn;
            towards *= size[0];
            int32_t draw_y = ((int32_t)towards >> 16) - (size[0] / 2) + y;
            int32_t draw_x = ((int32_t)(((screen_center - (uint32_t)x) * (uint32_t)draw[2]) << 1) >> 16) - (size[1] / 2) + x;
            VCALL(target, SURFACE_DRAW, image, draw_x, draw_y, 0, 0, 0);

            if (view->effect_timer == 0x100) {
                uint32_t new_spot = view->spot.word;
                uint32_t player = new_spot & 1;
                uint32_t hand_index = ((new_spot >> 6) & 0xff) + player * 849;
                VCALL(view, CARDVIEW_SET_CARD, GAME_VAR(uint32_t, ADDR(Player_Hand) + hand_index * 4) & 0xfff);
            }
            return;
        } else {
            int32_t timer = view->effect_timer;
            int32_t fade = cosine(timer & 0x1ff);
            int32_t grow = (cosine((timer / 2 - 0x80) & 0x1ff) >> 1) + 0x10000;
            draw[2] = fade < 0 ? 0 : fade >> 8;
            int32_t draw_height = (int32_t)((uint32_t)grow * (uint32_t)size[0]);
            int32_t draw_width = (int32_t)((uint32_t)grow * (uint32_t)size[1]);
            draw_height >>= 16;
            draw[1] = draw_height;
            draw_width >>= 16;
            draw[0] = draw_width;
            CALL_THIS(vtable_slot(target, 0x18), target, image, x - draw_width / 2, y - draw_height / 2,
                      draw[2], 0, draw, 0);
            return;
        }
    }

    if (view->move_progress != 0x100) {
        if (view->old_spot.place == PLACE_HAND || view->spot.place == PLACE_HAND) {
            uint32_t art = card_view_art(view);
            image = CALL(CardArt_GetHandPicture, art, 0);
        } else {
            uint32_t art = card_view_art(view);
            image = CALL(CardArt_GetFieldPicture, art, 0);
        }
        int32_t face = view->face;
        int32_t fold = face > 0x80 ? 0x100 - face : face;
        uint32_t scale = view->scale;
        if (scale == 0x10000 && view->angle == 0 && (face & 0xff) == 0) {
            VCALL(image, SURFACE_GET_SIZE, &size[1], &size[0]);
            CALL(Surface_BlitConvert, target, image, x - size[1] / 2, y - size[0] / 2, 0, 0, 0);
            return;
        }
        uint32_t turn_width = WIN32(MulDiv, scale, cosine(fold & 0x1ff), 0x10000);
        CALL(Surface_DrawRotated, target, image, x, y, view->angle, turn_width, scale, 0);
        return;
    }

    if (view->effect == 2) {
        int32_t timer = view->effect_timer;
        int32_t shake = (timer + ((timer >> 31) & 0xf)) >> 4;
        if (shake & 1)
            shake = -((timer + ((timer >> 31) & 0xf)) >> 4);
        x += shake / 2;
    }

    {
        int32_t angle = view->angle;
        uint32_t degrees = (angle + ((angle >> 31) & 0x7f)) >> 7;
        degrees *= 90;
        uint32_t flicker;
        uint32_t spot, seats, flip, selector, icon;
        volatile int32_t icon_index;

        uint32_t art = card_view_art(view);
        if (view->spot.place == PLACE_HAND)
            image = CALL(CardArt_GetHandPicture, art, degrees);
        else
            image = CALL(CardArt_GetFieldPicture, art, degrees);
        VCALL(image, SURFACE_GET_SIZE, &size[1], &size[0]);
        CALL(Surface_BlitConvert, target, image, x - size[1] / 2, y - size[0] / 2, 0, 0, 0);

        if (view->effect == 1) {
            int32_t timer = view->effect_timer;
            flicker = (((timer + ((timer >> 31) & 0x1f)) >> 5) & 1);
        } else {
            flicker = 0;
        }

        if (Cursor_CardObject == (uint32_t)view || flicker) {
            if (CardView_HoverGlow || flicker)
                VCALL(target, SURFACE_ADD_MIX, image, x - size[1] / 2, y - size[0] / 2, 0x40, 0, 0, 0);
            spot = view->spot.word;
            seats = Duel_Seats;
            flip = ((~spot) & 1) ^ (((uint8_t)~seats) & 1);
            if ((((spot ^ seats) & 1) == 0 || (spot & 0x8000)) && (spot & 0x3e) < 0x20) {
                Card *card = (Card *)CALL(Card_At, spot & 1, (spot >> 1) & 0x1f, (spot >> 6) & 0xff);
                flip = (~card->word >> 12 & 1) ^ (((uint8_t)~Duel_Seats) & 1);
            }
            selector = (uint32_t)CardView_Icons;
            icon = FIELD(uint32_t, selector, 0x50);
            icon_index = (view->spot.place == PLACE_HAND) + flip * 2;
            VCALL(icon, 0, &icon_index);
            VCALL(selector, ASSETLIST_USE, icon_index, 0xffffffffu);
            FIELD(uint32_t *, selector, 0x28)[icon_index] = 0;
            icon = FIELD(uint32_t *, selector, 0x60)[icon_index * 2 + 1];
            VCALL(icon, SURFACE_GET_SIZE, &draw[2], &draw[0]);
            if (view->spot.defense) {
                int32_t height = draw[2];
                int32_t width = draw[0];
                draw[0] = height;
                draw[2] = width;
                CALL(Sprite_DrawTurned, target, icon, x - width / 2, y - height / 2, 0x5a, 0x10000);
            } else {
                CALL(Surface_CopyKeyed, target, icon, x - draw[2] / 2, y - draw[0] / 2, 0, 0, 0);
            }
        }
        CALL(CardView_DrawStats, view, target);
    }
}

/* asks the icon list's texture manager for a slot and clears its entry there */
static uint32_t Icon_Slot_Acquire(Layout *list, uint32_t want) {
    volatile uint32_t slot = want;
    void *manager = list->list.ref.obj;
    VCALL(manager, 0, &slot);
    VCALL(list, 0x08, slot, 0xffffffffu);
    FIELD(uint32_t *, list, 0x28)[slot] = 0;
    return slot;
}

/* the picture one slot of the icon list holds */
static Surface *Icon_Texture(Layout *list, uint32_t slot) {
    return ((OwnedPtr *)list->list.images.first)[slot].ptr;
}

/* one of the number strip's per digit sizes from the layout file */
static uint32_t Font_Config(uint32_t entry) {
    uint8_t *entries = (uint8_t *)(uintptr_t)NumberFont_Pictures->list.names;
    return FIELD(uint32_t, entries, entry);
}

/* draws one icon picture aligned onto the target */
static void Draw_Icon(Surface *target, Surface *texture, uint32_t x, uint32_t y) {
    VCALL(target, SURFACE_DRAW_ALIGNED, texture, x, y, 0, 0x100);
}

/* draws the sliding gauge/arrows for a unit and updates its smoothed positions */
GAME_FN(0x4194d0, THISCALL, void, CardView_DrawStats, (CardView *self, Surface *target)) {
    NumberFont *font = (NumberFont *)&self->number_vtbl;
    uint32_t flags = self->spot.word;
    int32_t count = (int32_t)(((flags >> 1) & 0x1f) + ((flags >> 6) & 0xff));
    uint32_t out[3];

    if (count > 10) {
        self->attack = CALL(Card_Attack, self->card) & 0xffff;
        self->defense = CALL(Card_Defense, self->card) & 0xffff;
        return;
    }
    if ((flags & 0x3e) || ((((Duel_Seats ^ flags) & 1) != 0) && !(flags & 0x8000))) {
        self->attack = CALL(Card_Attack, self->card) & 0xffff;
        self->defense = CALL(Card_Defense, self->card) & 0xffff;
        goto done;
    }
    CALL(Monster_CalcStats, flags & 1, (uint32_t)count, (uint32_t)(uintptr_t)out);
    if (self->card != (out[0] & 0xffff)) goto done;

    {
        int32_t stats_attack = (int32_t)out[1];
        int32_t stats_defense = (int32_t)out[2];
        int32_t old_attack = self->attack;
        int32_t dx = stats_attack - old_attack;
        int32_t old_defense = self->defense;
        int32_t dy = stats_defense - old_defense;
        int32_t step = (int32_t)((uint32_t)(old_attack - stats_attack) * 7u);
        int32_t new_attack = stats_attack + ((step + ((step >> 31) & 7)) >> 3);
        step = (int32_t)((uint32_t)(old_defense - stats_defense) * 7u);
        int32_t new_defense = stats_defense + ((step + ((step >> 31) & 7)) >> 3);
        uint32_t width;
        self->attack = new_attack;
        self->defense = new_defense;

        font->glyphs = (Surface *)CALL(ImageList_Get, NumberFont_Pictures, 1);
        width = Font_Config(0xc);
        font->columns = width;
        if (width == 0) width = 10;
        font->columns = width;

        int32_t digit_width = (int32_t)CALL(NumberFont_GetDigitWidth, font);
        int32_t height = (int32_t)CALL(NumberFont_GetHeight, font);
        uint32_t own_side = (uint32_t)((((uint8_t)~Duel_Seats) ^ FIELD(uint8_t, self, 0x24)) & 1);
        int32_t stats_y = (int32_t)(((own_side ? 0x5cu : 0u) - 0x2eu) + FIELD(uint32_t, self, 0x34)) - height / 2;

        width = CALL(Card_Defense, (uint16_t)self->card) & 0xffff;
        if (new_defense > (int32_t)width) {
            font->glyphs = (Surface *)CALL(ImageList_Get, NumberFont_Pictures, 2);
            width = Font_Config(0x14);
        } else {
            uint32_t defense_now = CALL(Card_Defense, (uint16_t)self->card) & 0xffff;
            if (new_defense < (int32_t)defense_now) {
                font->glyphs = (Surface *)CALL(ImageList_Get, NumberFont_Pictures, 3);
                width = Font_Config(0x1c);
            } else {
                font->glyphs = (Surface *)CALL(ImageList_Get, NumberFont_Pictures, 1);
                width = Font_Config(0xc);
            }
        }
        font->columns = width;
        if (width == 0) width = 10;
        font->columns = width;

        int32_t half = digit_width / 2;
        int32_t wide = (digit_width * 5) / 2;
        int32_t defense_x = self->x + half + wide;
        uint32_t defense_fade = ((self->spot.word & 0x4000) ? 0x60u : 0u) + 0xa0u;
        int32_t text_width = (int32_t)CALL(NumberFont_MeasureWidth, font, new_defense, 0, 0);
        CALL(NumberFont_DrawFaded, font, target, (uint32_t)(text_width / 2 + defense_x), (uint32_t)stats_y,
             new_defense, defense_fade, 0, 0);

        if (dy > 0) {
            Layout *icons = CardView_Icons;
            uint32_t slot = Icon_Slot_Acquire(icons, ((Game_FrameCount >> 2) & 1) + 10);
            uint32_t arrow_y = (uint32_t)stats_y - ((Game_FrameCount >> 1) & 3) - 7;
            Draw_Icon(target, Icon_Texture(icons, slot), defense_x, arrow_y);
        } else if (dy < 0) {
            Layout *icons = CardView_Icons;
            uint32_t slot = Icon_Slot_Acquire(icons, ((Game_FrameCount >> 2) & 1) + 12);
            uint32_t arrow_y = ((Game_FrameCount >> 1) & 3) + (uint32_t)stats_y - 9;
            Draw_Icon(target, Icon_Texture(icons, slot), defense_x, arrow_y);
        }

        font->glyphs = (Surface *)CALL(ImageList_Get, NumberFont_Pictures, 1);
        width = Font_Config(0xc);
        font->columns = width;
        if (width == 0) width = 10;
        font->columns = width;
        CALL(NumberFont_DrawDigitFaded, font, target, (uint32_t)(self->x + half), (uint32_t)stats_y, 10, 0xa0, 0);

        width = CALL(Card_Attack, (uint16_t)self->card) & 0xffff;
        if (new_attack > (int32_t)width) {
            font->glyphs = Icon_Texture(NumberFont_Pictures, Icon_Slot_Acquire(NumberFont_Pictures, 2));
            width = Font_Config(0x14);
        } else {
            uint32_t attack_now = CALL(Card_Attack, (uint16_t)self->card) & 0xffff;
            if (new_attack < (int32_t)attack_now) {
                font->glyphs = Icon_Texture(NumberFont_Pictures, Icon_Slot_Acquire(NumberFont_Pictures, 3));
                width = Font_Config(0x1c);
            } else {
                font->glyphs = Icon_Texture(NumberFont_Pictures, Icon_Slot_Acquire(NumberFont_Pictures, 1));
                width = Font_Config(0xc);
            }
        }
        font->columns = width;
        if (width == 0) width = 10;
        font->columns = width;

        int32_t attack_x = self->x - half - wide;
        uint32_t attack_fade = ((self->spot.word & 0x4000) ? 0xffffffa0u : 0u) + 0x100u;
        text_width = (int32_t)CALL(NumberFont_MeasureWidth, font, new_attack, 0, 0);
        CALL(NumberFont_DrawFaded, font, target, (uint32_t)(text_width / 2 + attack_x), (uint32_t)stats_y,
             new_attack, attack_fade, 0, 0);

        if (dx > 0) {
            Layout *icons = CardView_Icons;
            uint32_t slot = Icon_Slot_Acquire(icons, ((Game_FrameCount >> 2) & 1) + 10);
            uint32_t arrow_y = (uint32_t)stats_y - ((Game_FrameCount >> 1) & 3) - 7;
            Draw_Icon(target, Icon_Texture(icons, slot), attack_x, arrow_y);
        } else if (dx < 0) {
            Layout *icons = CardView_Icons;
            uint32_t slot = Icon_Slot_Acquire(icons, ((Game_FrameCount >> 2) & 1) + 12);
            uint32_t arrow_y = ((Game_FrameCount >> 1) & 3) + (uint32_t)stats_y - 9;
            Draw_Icon(target, Icon_Texture(icons, slot), attack_x, arrow_y);
        }
    }

done:
    {
        uint32_t spot_word = self->spot.word;
        if ((spot_word & 0x8000) && ((spot_word & 0x3e) <= 0x14)) {
            CALL(CardView_DrawBonusIcons, self, target);
            CALL(CardView_DrawCounterBadge, self, target);
            CALL(CardView_DrawTurnCounter, self, target);
        }
    }
}

#define RD(a,o)   (*(uint32_t *)((uintptr_t)(a) + (o)))

/* the picture whose index the slot holds, loaded and marked as just used */
static uint32_t PictureAt(uint32_t icons, uint32_t *slot)
{
    VCALL(RD(icons, 0x50), 0, slot);
    VCALL(icons, 8, *slot, 0xffffffff);
    RD(RD(icons, 0x28), *slot * 4) = 0;
    return RD(RD(icons, 0x60), 4 + *slot * 8);
}

/* draws the race and attribute icons beside a card when an effect forces other ones than the card's own */
GAME_FN(0x419b70, THISCALL, void, CardView_DrawBonusIcons, (CardView *self, Surface *target)) {
    uint32_t s[14] = {0};   /* s[i] is frame offset 0x10 + 4*i */
    uint32_t spot = self->spot.word;
    uint32_t icons, picture, frame_width;
    int32_t sign, half, icon_y, icon_x;

    if (((uint8_t)spot & 0x3e) < 10) {
        CALL(Monster_CalcStats, spot & 1, ((spot >> 6) & 0xff) + ((spot >> 1) & 0x1f), &s[7]);
        uint32_t forced = (uint16_t)(s[7] >> 16);
        s[2] = forced >> 8;
        s[1] = forced & 0xff;
    } else {
        uint32_t kind, player, slot, offset;
        s[1] = 0;
        s[2] = 0;
        kind = CALL(Card_Kind, self->card) & 0xffff;
        spot = self->spot.word;
        player = spot & 1;
        slot = ((spot >> 6) & 0xff) + ((spot >> 1) & 0x1f);
        offset = slot * 0x90 + player * 0xd44;
        Place *place = (Place *)(ADDR(Place_Card) + offset);
        if ((int32_t)kind > KIND_PROHIBITION) {
            if (kind == KIND_SCROLL_OF_BEWITCHMENT) {
                s[2] = place->value;
            }
        } else if (kind == KIND_PROHIBITION) {
            /* the picture of the card named for Prohibition */
            uint32_t count = place->link_count;
            if ((int32_t)count > 0) {
                uint32_t i = 0;
                do {
                    if ((place->links[i].kind & 0xf) == LINK_PROHIBITED) {
                        int32_t mini_width = CardArt_MiniWidth;
                        int32_t mini_height = CardArt_MiniHeight;
                        s[5] = (uint32_t)(mini_width / 2);
                        s[6] = (uint32_t)(mini_height / 2);
                        icons = (uint32_t)CardArt_MiniList;
                        s[0] = place->link_from[i];
                        uint32_t art = PictureAt(icons, &s[0]);
                        VCALL(target, SURFACE_DRAW, art, self->x, self->y, 0, &s[5], 0);
                        return;
                    }
                    i++;
                } while ((int32_t)i < (int32_t)count);
            }
        } else if ((int32_t)kind >= KIND_DNA_SURGERY && (int32_t)kind <= KIND_THE_REGULATION_OF_TRIBE) {
            s[1] = place->value;
        }
    }

    s[7] = CardArt_MiniWidth;
    uint32_t seats = Duel_Seats;
    uint32_t shown_spot = self->spot.word;
    sign = 1 - 2 * (int32_t)((~seats & 1) ^ (~shown_spot & 1));
    half = (CardArt_MiniHeight * sign) / 2;
    icon_y = (int32_t)self->y - half;
    s[5] = (uint32_t)sign;

    if (s[1] != 0 && (int32_t)s[1] < TYPE_TRAP) {
        uint32_t forced_race = s[1];
        uint32_t card_race = CALL(Card_Type, self->card) & 0xffff;
        if (forced_race != card_race) {
            icons = (uint32_t)CardView_Icons;
            s[0] = 5;
            picture = PictureAt(icons, &s[0]);
            VCALL(picture, SURFACE_GET_SIZE, &s[3], &s[4]);
            icons = (uint32_t)CardView_Icons;
            frame_width = (uint32_t)((int32_t)s[3] / (int32_t)RD(RD(icons, 8), 0x2c));
            s[11] = 0;
            s[1] = 5;
            s[10] = (forced_race - 1) * frame_width;
            s[3] = frame_width;
            s[12] = forced_race * frame_width;
            s[13] = s[4];
            icon_x = (int32_t)self->x - (((int32_t)s[7] * sign) / 2);
            uint32_t shown = PictureAt(icons, &s[1]);
            VCALL(target, 0x4c,
                      shown,
                      (uint32_t)(icon_x - (int32_t)s[3] / 2),
                      (uint32_t)(icon_y - (int32_t)s[4] / 2),
                      &s[10], 0, 0);
        }
    }

    if (s[2] != 0 && (int32_t)s[2] < 7) {
        uint32_t forced_attribute = s[2];
        uint32_t card_attribute = CALL(Card_Attribute, self->card) & 0xffff;
        if (forced_attribute != card_attribute) {
            icons = (uint32_t)CardView_Icons;
            s[1] = 4;
            picture = PictureAt(icons, &s[1]);
            VCALL(picture, SURFACE_GET_SIZE, &s[3], &s[4]);
            icons = (uint32_t)CardView_Icons;
            frame_width = (uint32_t)((int32_t)s[3] / (int32_t)RD(RD(icons, 8), 0x24));
            s[11] = 0;
            s[2] = 4;
            s[10] = (forced_attribute - 1) * frame_width;
            s[3] = frame_width;
            s[12] = forced_attribute * frame_width;
            s[13] = s[4];
            icon_x = (((int32_t)s[7] * sign) / 2) + (int32_t)self->x;
            uint32_t shown = PictureAt(icons, &s[2]);
            icon_y = icon_y - (int32_t)s[4] / 2;
            icon_x = icon_x - (int32_t)s[3] / 2;
            VCALL(target, 0x4c,
                      shown,
                      (uint32_t)icon_x, (uint32_t)icon_y,
                      &s[10], 0, 0);
        }
    }
}

/* Draws the turn counter on a card: an icon with the number beside it, and with effect 3 a second strip once
 * the effect's timer has passed 0x100. */
GAME_FN(0x41a070, THISCALL, void, CardView_DrawTurnCounter, (CardView *self, uint32_t target)) {
    uint32_t spot = self->spot.word;
    uint32_t place = ((spot >> 6) & 0xff) + ((spot >> 1) & 0x1f);    /* the place plus the index */
    uint32_t offset = place * 0x90 + (spot & 1) * 0xd44;
    int32_t tile = (FIELD(uint8_t, ADDR(Place_Flags), offset) >> 2) & 0xf;
    int32_t flip = ((~Duel_Seats) & 1) ^ ((~spot) & 1);
    int32_t size = CardArt_MiniWidth;
    int32_t y = (1 - flip * 2) * (CardArt_MiniHeight / 2 - 5) + self->y;

    int32_t index, width, turns, height, x, frame;
    int32_t rect[4];
    turns = tile;
    if (tile == 0 && self->effect != 3) return;

    Layout *icons = CardView_Icons;
    index = 6;
    void *loader = icons->list.ref.obj;
    VCALL(loader, 0, &index);
    VCALL(icons, ASSETLIST_USE, index, -1);
    FIELD(uint32_t *, icons, 0x28)[index] = 0;
    void *image = ((OwnedPtr *)icons->list.images.first)[index].ptr;
    VCALL(image, SURFACE_GET_SIZE, &width, &height);

    icons = CardView_Icons;
    /* the picture holds as many frames side by side as its entry says */
    width = width / ((AssetEntry *)icons->list.names)[6].priority;
    if (self->effect == 3 && self->effect_timer < 0x100) {
        int32_t timer = self->effect_timer;
        frame = ((timer + ((timer >> 31) & 0x3f)) >> 6) + 2;    /* timer / 64 + 2 */
    } else {
        frame = (Game_FrameCount >> 4) % 3;
    }
    x = self->x;
    rect[0] = frame * width;
    rect[3] = height;
    rect[2] = (frame + 1) * width;
    rect[1] = 0;
    x -= size / 2;
    index = 6;
    loader = icons->list.ref.obj;
    VCALL(loader, 0, &index);
    VCALL(icons, ASSETLIST_USE, index, -1);
    FIELD(uint32_t *, icons, 0x28)[index] = 0;
    size = FIELD(int32_t, target, 0);
    image = ((OwnedPtr *)icons->list.images.first)[index].ptr;
    CALL_THIS(FIELD(uint32_t, size, 0x4c), target, image, x, y - (height + 1) / 2, rect, 0, 0);

    x += width;
    self->number_digits = CALL(ImageList_Get, NumberFont_Pictures, 8);
    uint32_t digit_width = ((AssetEntry *)NumberFont_Pictures->list.names)[8].priority;
    self->number_width = digit_width;
    if (digit_width == 0) digit_width = 10;
    self->number_width = digit_width;
    CALL(NumberFont_DrawCentered, &self->number_vtbl, target, x + 6, y, turns, 0, 0);

    if (self->effect == 3 && self->effect_timer >= 0x100) {
        icons = CardView_Icons;
        index = 7;
        loader = icons->list.ref.obj;
        VCALL(loader, 0, &index);
        VCALL(icons, ASSETLIST_USE, index, -1);
        FIELD(uint32_t *, icons, 0x28)[index] = 0;
        image = ((OwnedPtr *)icons->list.images.first)[index].ptr;
        /* the strip's size goes into two variables that are done with */
        VCALL(image, SURFACE_GET_SIZE, &turns, &size);

        icons = CardView_Icons;
        index = 7;
        int32_t step_width = turns / ((AssetEntry *)icons->list.names)[7].priority;
        uint32_t step = (-self->effect_timer >> 4) & 7;
        turns = step_width;
        rect[0] = step * step_width;
        rect[1] = 0;
        rect[2] = (step + 1) * step_width;
        rect[3] = size;
        loader = icons->list.ref.obj;
        VCALL(loader, 0, &index);
        VCALL(icons, ASSETLIST_USE, index, -1);
        FIELD(uint32_t *, icons, 0x28)[index] = 0;
        y -= size / 2;
        x -= turns / 2;
        x += 6;
        image = ((OwnedPtr *)icons->list.images.first)[index].ptr;
        VCALL(target, 0x4c, image, x, y, rect, 0, 0);
    }
}

/* Turns a kind into the index of its icon picture in the icon list and clears that picture's flag */
static int32_t Pick_Icon(Layout *icons, int32_t kind) {
    int32_t index = kind;
    void *ref_object = icons->list.ref.obj;
    VCALL(ref_object, 0, &index);
    VCALL(icons, 8, index, -1);
    FIELD(uint32_t *, icons, 0x28)[index] = 0;
    return index;
}

/* Draws a counter badge with its number on a table card, and a flashing frame while the card flashes */
GAME_FN(0x41a3b0, THISCALL, void, CardView_DrawCounterBadge, (CardView *self, void *target)) {
    uint16_t spot = self->spot.word;
    if ((uint8_t)(spot & 0x3e) >= 10)
        return;

    int32_t mini_width = CardArt_MiniWidth;
    int32_t mini_height = CardArt_MiniHeight;
    uint32_t place_flags = *(uint16_t *)(ADDR(Place_Flags)
        + (((spot >> 6) & 0xff) + ((spot >> 1) & 0x1f)) * 0x90 + (spot & 1) * 0xd44);
    uint32_t flip = (((uint32_t)~Duel_Seats) & 1) ^ (((uint32_t)~(uint32_t)spot) & 1);
    int32_t y = (1 - (int32_t)(flip * 2)) * (mini_height / 2 - 5) + self->y;
    int32_t counters = (place_flags >> 6) & 7;
    if (counters == 0 && self->effect != 4)
        return;

    Layout *icons = CardView_Icons;
    int32_t index = Pick_Icon(icons, 8);
    Surface *picture = ((OwnedPtr *)icons->list.images.first)[index].ptr;
    int32_t width, height;
    VCALL(picture, SURFACE_GET_SIZE, &width, &height);
    icons = CardView_Icons;
    int32_t frame_w = width / FIELD(int32_t, icons->list.names, 0x44);
    int32_t step;
    if (self->effect == 4 && self->effect_timer < 0x100) {
        int32_t timer = self->effect_timer;
        step = (timer + ((timer >> 31) & 0x3f)) >> 6;
    } else {
        step = 0;
    }
    int32_t rect[4];
    rect[0] = step * frame_w;
    rect[1] = 0;
    rect[2] = (step + 1) * frame_w;
    rect[3] = height;
    int32_t x = mini_width / 2 + self->x - 3;
    index = Pick_Icon(icons, 8);
    picture = ((OwnedPtr *)icons->list.images.first)[index].ptr;
    VCALL(target, 0x4c, picture, x - frame_w - 8, y - height / 2, rect, 0, 0);

    NumberFont *font = (NumberFont *)&self->number_vtbl;
    Layout *font_pictures = NumberFont_Pictures;
    font->glyphs = (Surface *)CALL(ImageList_Get, font_pictures, 8);
    font_pictures = NumberFont_Pictures;
    int32_t columns = FIELD(int32_t, font_pictures->list.names, 0x44);
    font->columns = columns;
    if (columns == 0)
        columns = 10;
    font->columns = columns;

    int32_t text_height = (int32_t)CALL(NumberFont_GetHeight, font);
    CALL_FAST(AT_NumberFont_Draw, font, target, target, x, y - text_height / 2, counters, 0, 0);

    if (self->effect != 4 || self->effect_timer < 0x100)
        return;

    icons = CardView_Icons;
    index = Pick_Icon(icons, 9);
    picture = ((OwnedPtr *)icons->list.images.first)[index].ptr;
    int32_t flash_width, flash_height;
    VCALL(picture, SURFACE_GET_SIZE, &flash_width, &flash_height);
    icons = CardView_Icons;
    int32_t flash_frame_w = flash_width / FIELD(int32_t, icons->list.names, 0x4c);
    int32_t phase = ((-self->effect_timer) >> 4) & 7;
    int32_t flash_rect[4];
    flash_rect[0] = phase * flash_frame_w;
    flash_rect[1] = 0;
    flash_rect[2] = (phase + 1) * flash_frame_w;
    flash_rect[3] = flash_height;
    index = Pick_Icon(icons, 9);
    int32_t flash_y = y - flash_height / 2;
    int32_t flash_x = x - flash_frame_w / 2 - 4;
    picture = ((OwnedPtr *)icons->list.images.first)[index].ptr;
    VCALL(target, 0x4c, picture, flash_x, flash_y, flash_rect, 0, 0);
}
