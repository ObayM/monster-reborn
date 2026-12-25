#include "../types/card_view.h"

/* per-side refresh of slot objects: updates hand/field slot positions and flags */
GAME_FN(0x41e7b0, THISCALL, void, CardViews_LayOut, (CardViews *self)) {
    uint32_t player;
    uint8_t *base = (uint8_t *)self;
    for (player = 0; player < 2; player++, base += 0x460) {
        uint32_t place;
        uint8_t *table_cursor;
        int32_t layer;
        uint32_t hand_index, hand_offset;

        for (place = 12; (int32_t)place <= 15; place++) {
            uint8_t *slot_obj = base + 0xd4 + (place - 12) * 16;
            CardView *view = FIELD(CardView *, slot_obj, 0);
            if (view != NULL) {
                uint32_t moving = VCALL(view, CARDVIEW_IS_MOVING) & 0xff;
                if (moving == 0) {
                    uint16_t spot_buffer;
                    uint16_t *spot_ptr = (uint16_t *)CALL(CardView_GetSpot, view, &spot_buffer);
                    uint16_t spot = *spot_ptr;
                    uint32_t add_flag;
                    uint32_t card;
                    Pile *pile;
                    SharedRef *slot;
                    if (((spot & 0x3e) == 0x1a) && ((spot & 0x3fc0) != 0))
                        add_flag = 0;
                    else
                        add_flag = 1;
                    card = FIELD(uint32_t, FIELD(uint8_t *, slot_obj, 0), 0x10);
                    pile = (Pile *)CALL(CardViews_GetPile, player, place);
                    VCALL(pile, PILE_ADD_CARD, card, add_flag);
                    slot = (SharedRef *)(slot_obj - 4);
                    VCALL(slot, 0x04);
                }
            }
        }

        layer = 0x810;
        table_cursor = base + 0x14;
        do {
            CardView *view = FIELD(CardView *, table_cursor, 0);
            if (view != NULL) {
                if (view->move_progress == 0x100)
                    view->layer = 0x100;
                else
                    view->layer = layer;
            }
            layer--;
            table_cursor += 0x10;
        } while (layer > 0x800);

        hand_index = 0;
        hand_offset = 0;
        for (;;) {
            uint8_t *hand_first = FIELD(uint8_t *, base, 4);
            CardView *view;
            uint32_t moving;
            if (hand_first == NULL) break;
            if (!(hand_index < (uint32_t)((FIELD(int32_t, base, 8) - (int32_t)(uintptr_t)hand_first) >> 4))) break;
            view = FIELD(CardView *, hand_first, hand_offset + 4);
            moving = VCALL(view, CARDVIEW_IS_MOVING) & 0xff;
            if (moving != 0) {
                CardView *moving_view = FIELD(CardView *, FIELD(uint8_t *, base, 4), hand_offset + 4);
                hand_index++;
                moving_view->layer = hand_offset + 0x800;
                hand_offset += 0x10;
            } else {
                CardView *still_view = FIELD(CardView *, FIELD(uint8_t *, base, 4), hand_offset + 4);
                still_view->layer = hand_offset + 0x200;
                CardView *spot_view = FIELD(CardView *, FIELD(uint8_t *, base, 4), hand_offset + 4);
                uint16_t spot_buffer, spot;
                uint32_t face_up;
                spot = *(uint16_t *)CALL(CardView_GetSpot, spot_view, &spot_buffer);
                if (player == (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1)) {
                    face_up = 1;
                } else {
                    uint32_t open = CALL(Player_HandIsOpen, player);
                    face_up = (open != 0) ? 1 : 0;
                }
                if ((uint32_t)(spot >> 15) != face_up) {
                    CardView *move_view;
                    spot ^= 0x8000;
                    spot_buffer = spot;
                    move_view = FIELD(CardView *, FIELD(uint8_t *, base, 4), hand_offset + 4);
                    CALL(CardView_MoveTo, move_view, &spot_buffer);
                }
                hand_index++;
                hand_offset += 0x10;
            }
        }
    }
}
