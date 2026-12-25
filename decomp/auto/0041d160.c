#include "../types/card_view.h"
#include "../types/duel.h"

typedef struct {
    uint8_t unknown_00[0x10];
    uint16_t spot;              /* 0x10 */
    SharedRef ref;              /* 0x14  to the new view */
    uint8_t unknown_24[0x14];
    uint32_t temp;              /* 0x38  the new view's memory, then the pile's spot */
} CreateFrame;

/* Builds the card view for a newly filled spot and links its shared reference into the hand or table,
 * then updates the pile's own view when the spot belongs to a pile. */
GAME_FN(0x41d160, THISCALL, void, CardViews_Create, (uint32_t self, uint32_t card_id, uint16_t *spot)) {
    CreateFrame *frame = (CreateFrame *)guest_frame();
    SharedRef *ref = &frame->ref;
    SharedRef pushed;
    uint16_t word = *spot;

    frame->spot = word;
    frame->ref.obj = NULL;
    frame->ref.vtbl = ADDR(CardViewRef_Vtable);
    frame->ref.prev = NULL;
    frame->ref.next = NULL;

    uint32_t view = CALL(Mem_Alloc, sizeof(CardView));
    frame->temp = view;
    if (view != 0)
        view = CALL(CardView_Construct, view, card_id);

    VCALL(&frame->ref, 4);
    if (view != 0) {
        frame->ref.obj = (void *)view;
        frame->ref.prev = ref;
        frame->ref.next = ref;
    }

    if ((word & 0x3e) == PLACE_HAND << 1) {
        frame->temp = (uint32_t)&pushed;
        pushed.vtbl = ADDR(CardViewRef_Vtable);
        if (frame->ref.next != NULL) {
            pushed.next = ref;
            pushed.prev = frame->ref.prev;
            frame->ref.prev->next = &pushed;
            frame->ref.prev = &pushed;
        } else {
            pushed.next = NULL;
            pushed.prev = NULL;
        }
        pushed.obj = frame->ref.obj;

        CALL(Vector_PushCardView, self + (frame->spot & 1) * sizeof(SideViews),
             pushed.vtbl, pushed.obj, pushed.next, pushed.prev);
        CALL(CardViews_RenumberHands, self);
    } else {
        uint32_t place = word & 0x3e;
        uint32_t entry;
        if (place < PLACE_FIELD << 1)
            entry = ((word >> 6) & 0xff) + ((word >> 1) & 0x1f);
        else
            entry = (word >> 1) & 0x1f;
        uint32_t player = word & 1;
        SharedRef *slot = (SharedRef *)(self + ((entry + 70 * player + 1) << 4));

        if (ref != slot) {
            VCALL(slot, 4);
            if (frame->ref.next != NULL) {
                slot->next = ref;
                slot->prev = frame->ref.prev;
                frame->ref.prev->next = slot;
                frame->ref.prev = slot;
            }
            slot->obj = frame->ref.obj;
        }

        uint32_t at = frame->spot;
        uint32_t pile = CALL(CardViews_GetPile, at & 1, (at >> 1) & 0x1f);
        if (pile != 0) {
            uint32_t pile_spot = CALL(CardView_GetSpot, pile, &frame->temp);
            frame->spot = *(uint16_t *)pile_spot;
            VCALL(pile, PILE_REMOVE_CARD);

            uint32_t where = frame->spot;
            uint32_t pile_place = (where >> 1) & 0x1f;
            if (pile_place >= PLACE_FUSION && pile_place <= PLACE_BANISHED) {
                uint32_t vtbl = FIELD(uint32_t, pile, 0);
                uint32_t top = CALL(CardView_GetSpot, pile, &frame->temp);
                uint32_t index = (*(uint16_t *)top >> 6) & 0xff;
                uint32_t card = CALL(Card_IdAt, where & 1, (where >> 1) & 0x1f, index);
                CALL_THIS(FIELD(uint32_t, vtbl, PILE_SET_CARD), pile, card & 0xffff);
            }
        }
    }

    view = (uint32_t)frame->ref.obj;
    CALL(CardView_MoveTo, view, &frame->spot);
    CALL(CardView_SnapToSpot, view);

    frame->ref.vtbl = ADDR(CardViewRef_Vtable);
    SharedRef *next = frame->ref.next;
    if (next != NULL) {
        if (next == ref) {
            void *obj = frame->ref.obj;
            if (obj != NULL)
                VCALL(obj, CARDVIEW_DELETE, 1);
        } else {
            next->prev = frame->ref.prev;
            frame->ref.prev->next = frame->ref.next;
        }
    }
}
