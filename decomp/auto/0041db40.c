#include "../types/std.h"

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
