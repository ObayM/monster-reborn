/* Creating, clearing and moving cards on the field */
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

/* dispatches a tagged 16-bit command through the object table; tag 0x16 runs the special list-cleanup path */
typedef struct CmdRefNode CmdRefNode;

struct CmdRefNode {
    uint32_t *vtbl;       /* 0x00 */
    uint32_t obj;         /* 0x04 */
    CmdRefNode *next;     /* 0x08 */
    CmdRefNode *prev;     /* 0x0c */
};
_Static_assert(offsetof(CmdRefNode, vtbl) == 0, "CmdRefNode.vtbl");
_Static_assert(offsetof(CmdRefNode, obj) == 4, "CmdRefNode.obj");
_Static_assert(offsetof(CmdRefNode, next) == 8, "CmdRefNode.next");
_Static_assert(offsetof(CmdRefNode, prev) == 0xc, "CmdRefNode.prev");

/* each side takes 0x46 sixteen-byte nodes: node 0 is the hand vector, nodes 1 to 0x15 the table refs,
 * the rest the piles. The spot word's bits 1 to 5 name a place, so the tag is the place doubled and
 * 0xb (the hand) shows up as 0x16; bits 6 to 13 are the index within the place */
GAME_FN(0x41d3f0, THISCALL, uint32_t, CardViews_Remove, (uint8_t *self, uint16_t *command))
{
    uint32_t word = *(volatile uint16_t *)command;
    uint32_t tag = word & 0x3e;
    CmdRefNode *nodes = (CmdRefNode *)self;

    if (tag == 0x16) {  /* the hand: erase one ref from the vector, the later ones stepping into its ring slot */
        CmdRefNode *side = nodes + (word & 1) * 0x46;
        CmdRefNode *first = *(CmdRefNode **)((uint8_t *)side + 4);
        CmdRefNode *last = *(CmdRefNode **)((uint8_t *)side + 8);
        CmdRefNode *hole = first + ((word >> 6) & 0xff);

        if (hole + 1 != last) {
            CmdRefNode *dest = hole;
            for (;;) {
                CmdRefNode *src = dest + 1;
                CALL_THIS(dest->vtbl[1], dest);
                if (src->next != NULL) {
                    dest->next = src;
                    dest->prev = src->prev;
                    src->prev->next = dest;
                    src->prev = dest;
                }
                dest->obj = src->obj;
                dest += 1;
                if (dest + 1 == last)
                    break;
            }
        }

        last = *(CmdRefNode **)((uint8_t *)side + 8);
        {
            CmdRefNode *spare = last - 1;
            if (spare != last) {
                do {
                    CALL_THIS(spare->vtbl[0], spare, 0);
                    spare += 1;
                } while (spare != last);
            }
        }
        {
            CmdRefNode *new_last = *(CmdRefNode **)((uint8_t *)side + 8);
            *(CmdRefNode **)((uint8_t *)side + 8) = new_last - 1;
        }

        word = *(volatile uint16_t *)command;
        CALL(Hand_RemoveCardPos, word & 1, (word >> 6) & 0xff);
        return CALL(CardViews_RenumberHands, self);
    }

    /* index 0x10 and up at a place below 5: the second table row, which starts at table[0x10] */
    if (tag < 0xa && (word & 0x3fc0) >= 0x400) {
        uint32_t node_index = ((word >> 1) & 0x1f) + 0x11 + (word & 1) * 0x46;
        CmdRefNode *node = nodes + node_index;
        return CALL_THIS(node->vtbl[1], node);
    }

    {   /* the table refs start one node after the hand vector; places below 10 hold several
         * cards, so the index adds on, the rest name their ref by the place alone */
        uint32_t node_index;
        if (tag < 0x14)
            node_index = ((word >> 6) & 0xff) + ((word >> 1) & 0x1f);
        else
            node_index = (word >> 1) & 0x1f;
        CmdRefNode *node = nodes + node_index + (word & 1) * 0x46 + 1;
        return CALL_THIS(node->vtbl[1], node);
    }
}

/* Finds the card view for a spot word, tells it where to move, and lets go of the temporary reference to it. */
GAME_FN(0x41d580, THISCALL, uint32_t, CardViews_MoveInPlace, (CardViews *self, uint16_t *src)) {
    SharedRef local;
    void *view = NULL;

    local.obj = NULL;
    local.vtbl = ADDR(CardViewRef_Vtable);
    local.prev = NULL;
    local.next = NULL;

    CardSpot spot;
    spot.word = *src;

    if (spot.place != 0x0b) {
        uint32_t entry;
        if (spot.place < 10) entry = spot.index + spot.place;
        else entry = spot.place;

        SharedRef *slot = &self->side[spot.player].table[entry];

        if (slot != &local) {
            CALL_THIS(GAME_VAR(uint32_t, ADDR(CardViewRef_Vtable) + 0x4), &local);
            if (slot->next != NULL) {
                SharedRef *prev = slot->prev;
                local.next = slot;
                local.prev = prev;
                prev->next = &local;
                slot->prev = &local;
            }
            view = slot->obj;
            local.obj = view;
        }
    }

    CALL(CardView_MoveTo, view, src);
    local.vtbl = ADDR(CardViewRef_Vtable);

    SharedRef *next = local.next;
    if (next == NULL) return 0;
    if (next == &local) {
        void *obj = local.obj;
        if (obj == NULL) return (uint32_t)(uintptr_t)&local;
        return VCALL(obj, CARDVIEW_DELETE, 1);
    }
    next->prev = local.prev;
    /* both are read again, the store above may have moved them */
    SharedRef *prev = *(SharedRef *volatile *)&local.prev;
    prev->next = *(SharedRef *volatile *)&local.next;
    return (uint32_t)(uintptr_t)prev;
}

/* copies a card view reference, releasing the destination's old view first */
static void Ref_CopyFrom(SharedRef *dst, SharedRef *src) {
    if (dst != src) {
        CALL_THIS(GAME_VAR(uint32_t, ADDR(CardViewRef_Vtable) + 0x4), dst);
        if (src->next != NULL) {
            dst->next = src;
            dst->prev = src->prev;
            src->prev->next = dst;
            src->prev = dst;
        }
        dst->obj = src->obj;
    }
}

/* returns the table reference belonging to a packed card spot */
static SharedRef *Ref_Slot(CardViews *self, uint16_t spot) {
    uint32_t index;
    if ((spot & 0x3e) < 0x14)
        index = ((spot >> 6) & 0xff) + ((spot >> 1) & 0x1f);
    else
        index = (spot >> 1) & 0x1f;
    return (SharedRef *)((uint8_t *)self + (index + 1 + (spot & 1) * 0x46) * 16);
}

/* moves a card view between two packed spots, updating hand vectors and table references */
GAME_FN(0x41d6c0, THISCALL, void, CardViews_Move, (CardViews *self, CardSpot *from, CardSpot *to)) {
    SharedRef *moved = (SharedRef *)((uint8_t *)guest_frame() + 0x14);
    SharedRef *entry;
    uint16_t spot;

    moved->obj = NULL;
    moved->vtbl = ADDR(CardViewRef_Vtable);
    moved->prev = NULL;
    moved->next = NULL;

    spot = from->word;
    if ((spot & 0x3e) == 0x16) {
        uint32_t player = spot & 1;
        uint32_t index = (spot >> 6) & 0xff;
        entry = (SharedRef *)self->side[player].hand.first + index;
        Ref_CopyFrom(moved, entry);

        player = spot & 1;
        index = (spot >> 6) & 0xff;
        {
            Vector *hand = &self->side[player].hand;
            SharedRef *ref = (SharedRef *)hand->first + index + 1;
            SharedRef *end = (SharedRef *)hand->last;
            while (ref != end) {
                CALL(SharedRef_Assign, ref - 1, ref);
                ref++;
            }
            end = (SharedRef *)hand->last;
            CALL_THIS(AT_Vector_DestroyRefs, hand, end - 1, end);
            hand->last -= sizeof(SharedRef);
        }
        CALL(Hand_RemoveCardPos, (uint32_t)(spot & 1), (uint32_t)((spot >> 6) & 0xff));
        CALL(CardViews_RenumberHands, self);
    } else if ((spot & 0x3e) < 10 && (spot & 0x3fc0) >= 0x400) {
        entry = (SharedRef *)((uint8_t *)self + (((spot >> 1) & 0x1f) + 0x11 + (uint32_t)(spot & 1) * 0x46) * 16);
        Ref_CopyFrom(moved, entry);
        entry = (SharedRef *)((uint8_t *)self + (((spot >> 1) & 0x1f) + 0x11 + (uint32_t)(spot & 1) * 0x46) * 16);
        CALL_THIS(((uint32_t *)entry->vtbl)[1], entry);
    } else {
        entry = Ref_Slot(self, spot);
        Ref_CopyFrom(moved, entry);
        entry = Ref_Slot(self, spot);
        CALL_THIS(((uint32_t *)entry->vtbl)[1], entry);
    }

    spot = to->word;
    if ((spot & 0x3e) == 0x16) {
        uint32_t pushed[4];
        SharedRef *slot = (SharedRef *)((uint8_t *)guest_frame() - 0x10);
        pushed[0] = ADDR(CardViewRef_Vtable);
        if (moved->next != NULL) {
            pushed[2] = (uint32_t)moved;
            pushed[3] = (uint32_t)moved->prev;
            moved->prev->next = slot;
            moved->prev = slot;
        } else {
            pushed[2] = 0;
            pushed[3] = 0;
        }
        pushed[1] = (uint32_t)moved->obj;
        CALL(Vector_PushCardView, &self->side[*(uint8_t *)to & 1].hand, pushed[0], pushed[1], pushed[2], pushed[3]);
        CALL(Hand_AddCardPos, (uint32_t)(*(uint8_t *)to & 1));
        CALL(CardViews_RenumberHands, self);
    } else {
        if ((spot & 0x3e) < 10 && (spot & 0x3fc0) >= 0x400) {
            entry = (SharedRef *)((uint8_t *)self + (((spot >> 1) & 0x1f) + 0x11 + (uint32_t)(spot & 1) * 0x46) * 16);
        } else {
            entry = Ref_Slot(self, spot);
        }
        if (entry != moved) {
            CALL_THIS(((uint32_t *)entry->vtbl)[1], entry);
            if (moved->next != NULL) {
                entry->next = moved;
                entry->prev = moved->prev;
                moved->prev->next = entry;
                moved->prev = entry;
            }
            entry->obj = moved->obj;
        }
    }

    CALL(CardView_MoveTo, moved->obj, to);

    moved->vtbl = ADDR(CardViewRef_Vtable);
    if (moved->next != NULL) {
        if (moved->next == moved) {
            if (moved->obj != NULL) {
                CALL_THIS(((uint32_t *)*(uint32_t *)moved->obj)[0], moved->obj, 1);
            }
        } else {
            moved->next->prev = moved->prev;
            moved->prev->next = moved->next;
        }
    }
}

/* releases dst's old reference, joins src's ring and takes over its object */
static void SharedRef_AssignLocal(SharedRef *dst, SharedRef *src) {
    if (dst == src)
        return;
    CALL_THIS(FIELD(uint32_t *, dst, 0)[1], dst);
    if (src->next != NULL) {
        dst->next = src;
        dst->prev = src->prev;
        src->prev->next = dst;
        src->prev = dst;
    }
    dst->obj = src->obj;
}

/* Swaps the card views named by two encoded spots, taking each out of its place and putting it into the other's. */
GAME_FN(0x41db40, THISCALL, uint32_t, CardViews_Swap, (uint8_t *self, uint16_t *first_spot, uint16_t *second_spot)) {
    uint32_t push_storage[4];
    uint8_t *frame = (uint8_t *)guest_frame();
    uint16_t *spot_ids = (uint16_t *)(frame + 0x14);
    SharedRef *taken = (SharedRef *)(frame + 0x1c);
    SharedRef *push_ref = (SharedRef *)push_storage;
    uint16_t *spot_id;
    SharedRef *taken_ref;
    uint16_t id;
    uint32_t table_index;
    uint32_t i;

    spot_ids[0] = *first_spot;
    spot_ids[1] = *second_spot;
    CALL(Array_ConstructEach, taken, 0x10, 2, AT_SharedRef_InitEmptyCardView, AT_SharedRef_DestructCardView);

    /* take the card view out of both source spots */
    for (i = 0; i < 2; ++i) {
        spot_id = &spot_ids[i];
        taken_ref = &taken[i];
        id = *spot_id;

        if ((id & 0x3e) == 0x16) {
            /* place 0x0b is the hand, whose references sit in a vector */
            uint32_t player;
            uint32_t hand_index;
            uint8_t *side;
            uint8_t *begin;
            SharedRef *target;

            player = id & 1;
            hand_index = (id >> 6) & 0xff;
            side = self + player * 0x460;
            begin = (uint8_t *)FIELD(uint32_t, side, 4);
            target = (SharedRef *)(begin + hand_index * 0x10);

            SharedRef_AssignLocal(taken_ref, target);

            id = *spot_id;
            player = id & 1;
            hand_index = (id >> 6) & 0xff;
            side = self + player * 0x460;
            begin = (uint8_t *)FIELD(uint32_t, side, 4);
            {
                uint8_t *end = (uint8_t *)FIELD(uint32_t, side, 8);
                uint8_t *current = begin + hand_index * 0x10;
                uint8_t *next = current + 0x10;
                while (next != end) {
                    CALL(SharedRef_Assign, (SharedRef *)current, (SharedRef *)next);
                    current += 0x10;
                    next += 0x10;
                }
            }
            {
                uint8_t *end = (uint8_t *)FIELD(uint32_t, side, 8);
                if (end - 0x10 != end) {
                    SharedRef *last = (SharedRef *)(end - 0x10);
                    CALL_THIS(FIELD(uint32_t *, last, 0)[0], last, 0);
                }
            }
            FIELD(uint32_t, side, 8) = FIELD(uint32_t, side, 8) - 0x10;

            id = *spot_id;
            CALL(Hand_RemoveCardPos, (uint32_t)(id & 1), (uint32_t)((id >> 6) & 0xff));
            CALL(CardViews_RenumberHands, self);
        } else {
            SharedRef *target;
            uint32_t player;

            if ((id & 0x3e) < 0x14)
                table_index = ((id >> 6) & 0xff) + ((id >> 1) & 0x1f);
            else
                table_index = (id >> 1) & 0x1f;
            player = id & 1;
            target = (SharedRef *)(self + (table_index + 1 + player * 0x46) * 0x10);
            SharedRef_AssignLocal(taken_ref, target);

            id = *spot_id;
            if ((id & 0x3e) < 0x14)
                table_index = ((id >> 6) & 0xff) + ((id >> 1) & 0x1f);
            else
                table_index = (id >> 1) & 0x1f;
            player = id & 1;
            target = (SharedRef *)(self + (table_index + 1 + player * 0x46) * 0x10);
            CALL_THIS(FIELD(uint32_t *, target, 0)[1], target);
        }
    }

    /* put each taken card view into the other spot */
    for (i = 0; i < 2; ++i) {
        spot_id = &spot_ids[1 - (int)i];
        taken_ref = &taken[i];
        id = *spot_id;

        if ((id & 0x3e) == 0x16) {
            uint32_t player;
            uint8_t *side;

            push_ref->vtbl = ADDR(CardViewRef_Vtable);
            if (taken_ref->next != NULL) {
                push_ref->next = taken_ref;
                push_ref->prev = taken_ref->prev;
                taken_ref->prev->next = push_ref;
                taken_ref->prev = push_ref;
            } else {
                push_ref->next = NULL;
                push_ref->prev = NULL;
            }
            push_ref->obj = taken_ref->obj;

            player = id & 1;
            side = self + player * 0x460;
            CALL(Vector_PushCardView, side, push_ref->vtbl, push_ref->obj,
                 push_ref->next, push_ref->prev);

            id = *spot_id;
            CALL(Hand_AddCardPos, (uint32_t)(id & 1));
            CALL(CardViews_RenumberHands, self);
        } else {
            SharedRef *target;
            uint32_t player;

            if ((id & 0x3e) < 0x14)
                table_index = ((id >> 6) & 0xff) + ((id >> 1) & 0x1f);
            else
                table_index = (id >> 1) & 0x1f;
            player = id & 1;
            target = (SharedRef *)(self + (table_index + 1 + player * 0x46) * 0x10);
            SharedRef_AssignLocal(target, taken_ref);
        }

        CALL(CardView_MoveTo, taken_ref->obj, spot_id);
    }

    return CALL(Array_DestructEach, taken, 0x10, 2, AT_SharedRef_DestructCardView);
}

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
