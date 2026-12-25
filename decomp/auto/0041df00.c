#include "../decomp.h"

typedef struct RefNode RefNode;
struct RefNode {
    void **vtbl;               /* 0x00 */
    void *obj;                 /* 0x04 */
    RefNode *next;             /* 0x08 */
    RefNode *prev;             /* 0x0c */
};
_Static_assert(offsetof(RefNode, vtbl) == 0x00 &&
               offsetof(RefNode, obj) == 0x04 &&
               offsetof(RefNode, next) == 0x08 &&
               offsetof(RefNode, prev) == 0x0c &&
               sizeof(RefNode) == 0x10, "RefNode");

/* clears dst, hooks it into the ring in src's place and copies the object over */
static void TakeRef(RefNode *dst, RefNode *src)
{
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

/* rebinds two token-selected shared references and releases the temporary reference */
GAME_FN(0x41df00, THISCALL, uint32_t, CardViews_Transfer,
        (uint8_t *self, uint16_t *from, uint16_t *to))
{
    RefNode local;
    RefNode temp;
    RefNode *slot;
    uint32_t spot;
    uint32_t place;
    uint32_t player;
    uint32_t index;
    uint32_t entry;

    local.obj = NULL;
    local.vtbl = (void **)ADDR(CardViewRef_Vtable);
    local.prev = NULL;
    local.next = NULL;

    spot = (uint32_t)*from;
    place = spot & 0x3e;
    if (place == 0x16) {
        player = spot & 1;
        {
            RefNode *base =
                *(RefNode **)(self + player * 0x460u + 4u);
            slot = base + ((spot >> 6) & 0xffu);
        }
        TakeRef(&local, slot);

        spot = (uint32_t)*from;
        player = spot & 1;
        index = (spot >> 6) & 0xffu;
        {
            RefNode *base =
                *(RefNode **)(self + player * 0x460u + 4u);
            RefNode *end =
                *(RefNode **)(self + player * 0x460u + 8u);
            RefNode *cur = base + index + 1u;
            while (cur != end) {
                CALL(SharedRef_Assign, cur - 1, cur);
                cur++;
            }
        }
        {
            RefNode *end =
                *(RefNode **)(self + player * 0x460u + 8u);
            CALL(Vector_DestroyRefs, (uint8_t *)(end - 1), (uint8_t *)end);
        }
        {
            RefNode *end =
                *(RefNode **)(self + player * 0x460u + 8u);
            *(RefNode **)(self + player * 0x460u + 8u) = end - 1;
        }
        spot = (uint32_t)*from;
        CALL(Hand_RemoveCardPos, spot & 1u, (spot >> 6) & 0xffu);
        CALL(CardViews_RenumberHands, self);
    } else if (place < 0x0a && (spot & 0x3fc0u) >= 0x400u) {
        player = spot & 1u;
        slot = (RefNode *)(self +
               (((spot >> 1) & 0x1fu) + 0x11u + player * 0x46u) * 0x10u);
        TakeRef(&local, slot);

        spot = (uint32_t)*from;
        player = spot & 1u;
        slot = (RefNode *)(self +
               (((spot >> 1) & 0x1fu) + 0x11u + player * 0x46u) * 0x10u);
        CALL_THIS(((uint32_t *)slot->vtbl)[1], slot);
    } else {
        player = spot & 1u;
        if (place < 0x14) {
            entry = ((spot >> 6) & 0xffu) + ((spot >> 1) & 0x1fu);
        } else {
            entry = (spot >> 1) & 0x1fu;
        }
        slot = (RefNode *)(self +
               (entry + 1u + player * 0x46u) * 0x10u);
        TakeRef(&local, slot);

        spot = (uint32_t)*from;
        place = spot & 0x3e;
        player = spot & 1u;
        if (place < 0x14) {
            entry = ((spot >> 6) & 0xffu) + ((spot >> 1) & 0x1fu);
        } else {
            entry = (spot >> 1) & 0x1fu;
        }
        slot = (RefNode *)(self +
               (entry + 1u + player * 0x46u) * 0x10u);
        CALL_THIS(((uint32_t *)slot->vtbl)[1], slot);
    }

    spot = (uint32_t)*to;
    place = spot & 0x3e;
    if (place == 0x16) {
        temp.vtbl = (void **)ADDR(CardViewRef_Vtable);
        if (local.next != NULL) {
            temp.next = &local;
            temp.prev = local.prev;
            local.prev->next = &temp;
            local.prev = &temp;
        } else {
            temp.next = NULL;
            temp.prev = NULL;
        }
        temp.obj = local.obj;

        player = (uint32_t)(*(uint8_t *)to) & 1u;
        CALL(Vector_PushCardView, self + player * 0x460u,
                  temp.vtbl, temp.obj, temp.next, temp.prev);

        player = (uint32_t)(*(uint8_t *)to) & 1u;
        CALL(Hand_AddCardPos, player);
        CALL(CardViews_RenumberHands, self);
    } else {
        if (place < 0x0a && (spot & 0x3fc0u) >= 0x400u) {
            player = spot & 1u;
            slot = (RefNode *)(self +
                   (((spot >> 1) & 0x1fu) + 0x11u + player * 0x46u) * 0x10u);
        } else {
            player = spot & 1u;
            if (place < 0x14) {
                entry = ((spot >> 6) & 0xffu) + ((spot >> 1) & 0x1fu);
            } else {
                entry = (spot >> 1) & 0x1fu;
            }
            slot = (RefNode *)(self +
                   (entry + 1u + player * 0x46u) * 0x10u);
        }

        if (slot != &local) {
            CALL_THIS(((uint32_t *)slot->vtbl)[1], slot);
            if (local.next != NULL) {
                slot->next = &local;
                slot->prev = local.prev;
                local.prev->next = slot;
                local.prev = slot;
            }
            slot->obj = local.obj;
        }
    }

    {
        void *obj = local.obj;
        CALL(CardView_MoveTo, obj, to);
        CALL(CardView_SnapToSpot, obj);
    }

    local.vtbl = (void **)ADDR(CardViewRef_Vtable);
    return CALL(SharedRef_Release, &local);
}
