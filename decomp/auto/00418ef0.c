#include "../types/asset_list.h"
#include "../types/card_view.h"
#include "../types/duel.h"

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
