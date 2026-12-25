#include "../decomp.h"

/* Builds the card view for a newly filled spot and links its shared reference into the hand or table,
 * then updates the pile's own view when the spot belongs to a pile. */
GAME_FN(0x41d160, THISCALL, void, CardViews_Create, (uint32_t self, uint32_t card_id, uint16_t *spot)) {
    uint32_t node_words[4];
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t ref_addr = (uint32_t)(frame + 0x14);
    uint16_t spot_word = *spot;
    uint32_t allocation, view, vtbl;

    FIELD(uint16_t, frame, 0x10) = spot_word;
    FIELD(uint32_t, frame, 0x18) = 0;
    FIELD(uint32_t, frame, 0x14) = ADDR(CardViewRef_Vtable);
    FIELD(uint32_t, frame, 0x20) = 0;
    FIELD(uint32_t, frame, 0x1c) = 0;

    allocation = CALL(Mem_Alloc, 0xb8);
    FIELD(uint32_t, frame, 0x38) = allocation;

    if (allocation == 0) {
        view = 0;
    } else {
        view = CALL(CardView_Construct, allocation, card_id);
    }

    vtbl = FIELD(uint32_t, frame, 0x14);
    CALL_THIS(FIELD(uint32_t, (void *)vtbl, 4), ref_addr);

    if (view != 0) {
        FIELD(uint32_t, frame, 0x18) = view;
        FIELD(uint32_t, frame, 0x20) = ref_addr;
        FIELD(uint32_t, frame, 0x1c) = ref_addr;
    }

    if ((spot_word & 0x3e) == 0x16) {
        uint8_t *node_bytes = (uint8_t *)node_words;
        uint32_t node_addr = (uint32_t)node_bytes;
        uint32_t last_ref;

        FIELD(uint32_t, frame, 0x38) = node_addr;
        FIELD(uint32_t, node_bytes, 0) = ADDR(CardViewRef_Vtable);

        if (FIELD(uint32_t, frame, 0x1c) != 0) {
            FIELD(uint32_t, node_bytes, 8) = ref_addr;
            FIELD(uint32_t, node_bytes, 0xc) = FIELD(uint32_t, frame, 0x20);
            last_ref = FIELD(uint32_t, frame, 0x20);
            FIELD(uint32_t, (void *)last_ref, 8) = node_addr;
            FIELD(uint32_t, frame, 0x20) = node_addr;
        } else {
            FIELD(uint32_t, node_bytes, 8) = 0;
            FIELD(uint32_t, node_bytes, 0xc) = 0;
        }

        FIELD(uint32_t, node_bytes, 4) = FIELD(uint32_t, frame, 0x18);

        CALL(Vector_PushCardView,
             self + ((uint32_t)(FIELD(uint16_t, frame, 0x10) & 1) * 0x460u),
             FIELD(uint32_t, node_bytes, 0),
             FIELD(uint32_t, node_bytes, 4),
             FIELD(uint32_t, node_bytes, 8),
             FIELD(uint32_t, node_bytes, 0xc));
        CALL(CardViews_RenumberHands, self);
    } else {
        uint16_t place_bits = (uint16_t)(spot_word & 0x3e);
        uint32_t slot_index, player, slot_addr, packed_spot, pile;

        if (place_bits < 0x14) {
            slot_index = ((uint32_t)(spot_word >> 6) & 0xffu) + ((uint32_t)(spot_word >> 1) & 0x1fu);
        } else {
            slot_index = (uint32_t)(spot_word >> 1) & 0x1fu;
        }

        player = (uint32_t)(spot_word & 1);
        slot_addr = self + ((slot_index + 70u * player + 1u) << 4);

        if (slot_addr != ref_addr) {
            uint32_t slot_vtbl = FIELD(uint32_t, (void *)slot_addr, 0);
            CALL_THIS(FIELD(uint32_t, (void *)slot_vtbl, 4), slot_addr);

            if (FIELD(uint32_t, frame, 0x1c) != 0) {
                uint32_t last_ref;
                FIELD(uint32_t, (void *)slot_addr, 8) = ref_addr;
                FIELD(uint32_t, (void *)slot_addr, 0xc) = FIELD(uint32_t, frame, 0x20);
                last_ref = FIELD(uint32_t, frame, 0x20);
                FIELD(uint32_t, (void *)last_ref, 8) = slot_addr;
                FIELD(uint32_t, frame, 0x20) = slot_addr;
            }
            FIELD(uint32_t, (void *)slot_addr, 4) = FIELD(uint32_t, frame, 0x18);
        }

        packed_spot = FIELD(uint16_t, frame, 0x10);
        pile = CALL(CardViews_GetPile, packed_spot & 1u, (packed_spot >> 1) & 0x1fu);

        if (pile != 0) {
            uint32_t pile_spot = CALL(CardView_GetSpot, pile, (uint32_t)(frame + 0x38));
            uint32_t pile_vtbl, pile_spot_word, pile_place;

            FIELD(uint16_t, frame, 0x10) = FIELD(uint16_t, (void *)pile_spot, 0);

            pile_vtbl = FIELD(uint32_t, (void *)pile, 0);
            CALL_THIS(FIELD(uint32_t, (void *)pile_vtbl, 0x1c), pile);

            pile_spot_word = FIELD(uint16_t, frame, 0x10);
            pile_place = (pile_spot_word >> 1) & 0x1fu;
            if (pile_place >= 0x0cu && pile_place <= 0x0fu) {
                uint32_t pile_vtbl_again = FIELD(uint32_t, (void *)pile, 0);
                uint32_t top_spot = CALL(CardView_GetSpot, pile, (uint32_t)(frame + 0x38));
                uint32_t top_index = ((uint32_t)FIELD(uint16_t, (void *)top_spot, 0) >> 6) & 0xffu;
                uint32_t top_card = CALL(Card_IdAt, pile_spot_word & 1u, (pile_spot_word >> 1) & 0x1fu, top_index);
                CALL_THIS(FIELD(uint32_t, (void *)pile_vtbl_again, 0x10), pile, top_card & 0xffffu);
            }
        }
    }

    {
        uint32_t made_view = FIELD(uint32_t, frame, 0x18);
        uint32_t next_ref;

        CALL(CardView_MoveTo, made_view, (uint32_t)(frame + 0x10));
        CALL(CardView_SnapToSpot, made_view);

        FIELD(uint32_t, frame, 0x14) = ADDR(CardViewRef_Vtable);
        next_ref = FIELD(uint32_t, frame, 0x1c);

        if (next_ref != 0) {
            if (next_ref == ref_addr) {
                uint32_t owned_view = FIELD(uint32_t, frame, 0x18);
                if (owned_view != 0) {
                    uint32_t view_vtbl = FIELD(uint32_t, (void *)owned_view, 0);
                    CALL_THIS(FIELD(uint32_t, (void *)view_vtbl, 0), owned_view, 1);
                }
            } else {
                uint32_t last_ref;
                FIELD(uint32_t, (void *)next_ref, 0xc) = FIELD(uint32_t, frame, 0x20);
                last_ref = FIELD(uint32_t, frame, 0x20);
                FIELD(uint32_t, (void *)last_ref, 8) = FIELD(uint32_t, frame, 0x1c);
            }
        }
    }
}
