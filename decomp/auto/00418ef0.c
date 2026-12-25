#include "../types/card_view.h"
#include "../pictures.h"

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
    if (FIELD(int32_t, view, 0x48) < 0x80)
        return CardView_BackPictures;
    return (uint32_t)&view->art;
}

/* draws the card through the target surface, rotated, scaled or flipped depending on its effect */
GAME_FN(0x418ef0, THISCALL, void, CardView_Draw, (CardView *view, uint32_t target)) {
    int32_t size[2];    /* size[1] width, size[0] height */
    int32_t draw[3];    /* draw[0] width, draw[1] height, draw[2] fade or the cosine */
    int32_t x, y;
    uint32_t picture;

    if (FIELD(uint8_t, view, 0x20) == 0)
        return;

    y = FIELD(int32_t, view, 0x34);
    x = FIELD(int32_t, view, 0x30);

    if (FIELD(int32_t, view, 0x18) == 5) {
        uint32_t art = card_view_art(view);
        int32_t angle = FIELD(int32_t, view, 0x40);
        uint32_t degrees = (uint32_t)((((int32_t)(angle + ((angle >> 31) & 0x7f))) >> 7) * 90);
        uint32_t spot;
        if ((FIELD(uint8_t, view, 0x24) & 0x3e) == 0x16)
            picture = CALL(CardArt_GetHandPicture, art, degrees);
        else
            picture = CALL(CardArt_GetFieldPicture, art, degrees);
        CALL_THIS(vtable_slot(picture, 0x38), picture, (uint32_t)&size[1], (uint32_t)&size[0]);
        spot = FIELD(uint16_t, view, 0x24);
        if ((spot & 0x3e) == 0x16) {
            /* the card flies to the hand, turned towards its owner */
            int32_t timer = FIELD(int32_t, view, 0x1c);
            uint32_t screen_center = GAME_VAR(uint32_t, 0x5db570);
            int32_t cos_turn = cosine((uint32_t)((timer / 2) - 0x80) & 0x1ff);
            uint32_t flip = (((uint8_t)~Duel_Seats) & 1) ^ ((~spot) & 1);
            uint32_t towards = 1 - (flip << 1);
            int32_t draw_y, draw_x;

            draw[2] = cos_turn;
            towards = towards * (uint32_t)cos_turn;
            towards = towards * (uint32_t)size[0];
            draw_y = ((int32_t)towards >> 16) - (size[0] / 2) + y;
            draw_x = ((int32_t)(((screen_center - (uint32_t)x) * (uint32_t)draw[2]) << 1) >> 16) - (size[1] / 2) + x;
            CALL_THIS(vtable_slot(target, 0xc), target, picture, (uint32_t)draw_x, (uint32_t)draw_y, 0, 0, 0);

            if (FIELD(int32_t, view, 0x1c) == 0x100) {
                uint32_t new_spot = FIELD(uint16_t, view, 0x24);
                uint32_t player = new_spot & 1;
                uint32_t hand_index = ((new_spot >> 6) & 0xff) + player * 849;
                CALL_THIS(vtable_slot((uint32_t)view, 0x10), (uint32_t)view,
                          GAME_VAR(uint32_t, ADDR(Player_Hand) + hand_index * 4) & 0xfff);
            }
            return;
        } else {
            int32_t timer = FIELD(int32_t, view, 0x1c);
            int32_t fade = cosine((uint32_t)timer & 0x1ff);
            int32_t grow = (cosine((uint32_t)((timer / 2) - 0x80) & 0x1ff) >> 1) + 0x10000;
            int32_t draw_width, draw_height;
            if (fade < 0) draw[2] = 0; else draw[2] = fade >> 8;
            draw_height = (int32_t)((uint32_t)grow * (uint32_t)size[0]);
            draw_width = (int32_t)((uint32_t)grow * (uint32_t)size[1]);
            draw_height >>= 16;
            draw[1] = draw_height;
            draw_width >>= 16;
            draw[0] = draw_width;
            CALL_THIS(vtable_slot(target, 0x18), target, picture,
                      (uint32_t)(x - (draw_width / 2)), (uint32_t)(y - (draw_height / 2)),
                      (uint32_t)draw[2], 0, (uint32_t)&draw[0], 0);
            return;
        }
    }

    if (FIELD(int32_t, view, 0x14) != 0x100) {
        uint32_t art;
        int32_t face, fold;
        uint32_t scale;

        if ((FIELD(uint8_t, view, 0x26) & 0x3e) == 0x16 || (FIELD(uint8_t, view, 0x24) & 0x3e) == 0x16) {
            art = card_view_art(view);
            picture = CALL(CardArt_GetHandPicture, art, 0);
        } else {
            art = card_view_art(view);
            picture = CALL(CardArt_GetFieldPicture, art, 0);
        }
        face = FIELD(int32_t, view, 0x48);
        if (face > 0x80) fold = 0x100 - face; else fold = face;
        scale = FIELD(uint32_t, view, 0x44);
        if (scale == 0x10000 && FIELD(int32_t, view, 0x40) == 0 && (face & 0xff) == 0) {
            CALL_THIS(vtable_slot(picture, 0x38), picture, (uint32_t)&size[1], (uint32_t)&size[0]);
            x = x + (-(size[1] / 2));
            CALL(Surface_BlitConvert, target, picture, x, (uint32_t)(y + (-(size[0] / 2))), 0, 0, 0);
            return;
        }
        {
            uint32_t turn_width = WIN32(MulDiv, scale,
                                            (uint32_t)cosine((uint32_t)fold & 0x1ff), 0x10000);
            CALL(Surface_DrawRotated, target, picture, x, y,
                       FIELD(uint32_t, view, 0x40), turn_width, scale, 0);
        }
        return;
    }

    if (FIELD(int32_t, view, 0x18) == 2) {
        int32_t timer = FIELD(int32_t, view, 0x1c);
        int32_t shake = (timer + ((timer >> 31) & 0xf)) >> 4;
        if (shake & 1)
            shake = -((timer + ((timer >> 31) & 0xf)) >> 4);
        x += shake / 2;
    }

    {
        uint32_t art;
        int32_t angle = FIELD(int32_t, view, 0x40);
        uint32_t degrees = (uint32_t)((((int32_t)(angle + ((angle >> 31) & 0x7f))) >> 7) * 90);
        uint32_t dst;
        uint32_t flicker;
        uint32_t spot, seats, flip, selector, icon;
        volatile int32_t icon_index;

        art = card_view_art(view);
        if ((FIELD(uint8_t, view, 0x24) & 0x3e) == 0x16)
            picture = CALL(CardArt_GetHandPicture, art, degrees);
        else
            picture = CALL(CardArt_GetFieldPicture, art, degrees);
        CALL_THIS(vtable_slot(picture, 0x38), picture, (uint32_t)&size[1], (uint32_t)&size[0]);
        dst = target;
        CALL(Surface_BlitConvert, dst, picture, (uint32_t)(x - (size[1] / 2)),
                   (uint32_t)(y - (size[0] / 2)), 0, 0, 0);

        if (FIELD(int32_t, view, 0x18) == 1) {
            int32_t timer = FIELD(int32_t, view, 0x1c);
            flicker = (((timer + ((timer >> 31) & 0x1f)) >> 5) & 1);
        } else {
            flicker = 0;
        }

        if (Cursor_CardObject == (uint32_t)view || flicker != 0) {
            if (CardView_HoverGlow != 0 || flicker != 0) {
                CALL_THIS(vtable_slot(dst, 0xac), dst, picture,
                          (uint32_t)(x - (size[1] / 2)), (uint32_t)(y - (size[0] / 2)), 0x40, 0, 0, 0);
            }
            spot = FIELD(uint16_t, view, 0x24);
            seats = Duel_Seats;
            flip = ((~spot) & 1) ^ (((uint8_t)~seats) & 1);
            if ((((spot ^ seats) & 1) == 0 || (spot & 0x8000) != 0) && (spot & 0x3e) < 0x20) {
                uint32_t card = CALL(Card_At, spot & 1, (spot >> 1) & 0x1f, (spot >> 6) & 0xff);
                flip = (((~FIELD(uint32_t, (uint8_t *)card, 0)) >> 12) & 1) ^
                       (((uint8_t)~Duel_Seats) & 1);
            }
            selector = (uint32_t)CardView_Icons;
            icon = FIELD(uint32_t, (uint8_t *)selector, 0x50);
            icon_index = (int32_t)((((FIELD(uint8_t, view, 0x24) & 0x3e) == 0x16) ? 1u : 0u) + flip * 2);
            CALL_THIS(vtable_slot(icon, 0), icon, (uint32_t)&icon_index);
            CALL_THIS(vtable_slot(selector, 8), selector, (uint32_t)icon_index, 0xffffffff);
            FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, (uint8_t *)selector, 0x28),
                  (uint32_t)icon_index * 4) = 0;
            icon = FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, (uint8_t *)selector, 0x60),
                         (uint32_t)icon_index * 8 + 4);
            CALL_THIS(vtable_slot(icon, 0x38), icon, (uint32_t)&draw[2], (uint32_t)&draw[0]);
            if (FIELD(uint8_t, view, 0x25) & 0x40) {
                int32_t height = draw[2];
                int32_t width = draw[0];
                draw[0] = height;
                draw[2] = width;
                CALL(Sprite_DrawTurned, target, icon, (uint32_t)(x - (width / 2)),
                           (uint32_t)(y - (height / 2)), 0x5a, 0x10000);
            } else {
                CALL(Surface_CopyKeyed, target, icon, (uint32_t)(x - (draw[2] / 2)),
                          (uint32_t)(y - (draw[0] / 2)), 0, 0, 0);
            }
            dst = target;
        }
        CALL(CardView_DrawStats, (uint32_t)view, dst);
    }
}
