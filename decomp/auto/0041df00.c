#include "../types/card_view.h"
#include "../types/duel.h"

static SideViews *Side(CardViews *views, uint32_t player)
{
    return (SideViews *)((uint8_t *)views + player * sizeof(SideViews));
}

/* side[player].table[entry] */
static SharedRef *TableRef(CardViews *views, uint32_t player, uint32_t entry)
{
    return (SharedRef *)((uint8_t *)views + (entry + 1 + player * 0x46) * sizeof(SharedRef));
}

/* the table entry of a spot: monsters and spells go by place and index together */
static uint32_t Spot_Entry(uint32_t spot, uint32_t place)
{
    if (place < PLACE_FIELD << 1)
        return ((spot >> 6) & 0xff) + ((spot >> 1) & 0x1f);
    return (spot >> 1) & 0x1f;
}

/* empties dst and joins it to src's ring */
static void Ref_Take(SharedRef *dst, SharedRef *src)
{
    if (dst != src) {
        CALL_THIS(CardViewRef_Vtable[1], dst);
        if (src->next != NULL) {
            dst->next = src;
            dst->prev = src->prev;
            src->prev->next = dst;
            src->prev = dst;
        }
        dst->obj = src->obj;
    }
}

/* moves the card view at one spot to another and starts it on its way there */
GAME_FN(0x41df00, THISCALL, uint32_t, CardViews_Transfer, (CardViews *self, uint16_t *from, uint16_t *to)) {
    SharedRef moving;
    SharedRef pushed;

    moving.obj = NULL;
    moving.vtbl = ADDR(CardViewRef_Vtable);
    moving.prev = NULL;
    moving.next = NULL;

    uint32_t spot = *from;
    uint32_t place = spot & 0x3e;
    if (place == PLACE_HAND << 1) {
        Ref_Take(&moving, (SharedRef *)Side(self, spot & 1)->hand.first + ((spot >> 6) & 0xff));

        /* close the gap in the hand */
        spot = *from;
        uint32_t player = spot & 1;
        SharedRef *end = (SharedRef *)Side(self, player)->hand.last;
        for (SharedRef *ref = (SharedRef *)Side(self, player)->hand.first + ((spot >> 6) & 0xff) + 1; ref != end; ref++)
            CALL(SharedRef_Assign, ref - 1, ref);
        CALL(Vector_DestroyRefs, (SharedRef *)Side(self, player)->hand.last - 1, Side(self, player)->hand.last);
        Side(self, player)->hand.last -= sizeof(SharedRef);

        spot = *from;
        CALL(Hand_RemoveCardPos, spot & 1, (spot >> 6) & 0xff);
        CALL(CardViews_RenumberHands, self);
    } else if (place < PLACE_SPELL << 1 && (spot & 0x3fc0) >= 16 << 6) {
        Ref_Take(&moving, TableRef(self, spot & 1, ((spot >> 1) & 0x1f) + 16));

        spot = *from;
        SharedRef *slot = TableRef(self, spot & 1, ((spot >> 1) & 0x1f) + 16);
        VCALL(slot, 4);
    } else {
        Ref_Take(&moving, TableRef(self, spot & 1, Spot_Entry(spot, place)));

        spot = *from;
        SharedRef *slot = TableRef(self, spot & 1, Spot_Entry(spot, spot & 0x3e));
        VCALL(slot, 4);
    }

    spot = *to;
    place = spot & 0x3e;
    if (place == PLACE_HAND << 1) {
        pushed.vtbl = ADDR(CardViewRef_Vtable);
        if (moving.next != NULL) {
            pushed.next = &moving;
            pushed.prev = moving.prev;
            moving.prev->next = &pushed;
            moving.prev = &pushed;
        } else {
            pushed.next = NULL;
            pushed.prev = NULL;
        }
        pushed.obj = moving.obj;

        CALL(Vector_PushCardView, &Side(self, *(uint8_t *)to & 1)->hand,
             pushed.vtbl, pushed.obj, pushed.next, pushed.prev);
        CALL(Hand_AddCardPos, *(uint8_t *)to & 1);
        CALL(CardViews_RenumberHands, self);
    } else {
        SharedRef *slot;
        if (place < PLACE_SPELL << 1 && (spot & 0x3fc0) >= 16 << 6)
            slot = TableRef(self, spot & 1, ((spot >> 1) & 0x1f) + 16);
        else
            slot = TableRef(self, spot & 1, Spot_Entry(spot, place));

        if (slot != &moving) {
            VCALL(slot, 4);
            if (moving.next != NULL) {
                slot->next = &moving;
                slot->prev = moving.prev;
                moving.prev->next = slot;
                moving.prev = slot;
            }
            slot->obj = moving.obj;
        }
    }

    CardView *view = (CardView *)moving.obj;
    CALL(CardView_MoveTo, view, to);
    CALL(CardView_SnapToSpot, view);

    moving.vtbl = ADDR(CardViewRef_Vtable);
    return CALL(SharedRef_Release, &moving);
}
