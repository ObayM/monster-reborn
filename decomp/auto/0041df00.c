#include "../decomp.h"

typedef struct RefNode_41df00 RefNode_41df00;
struct RefNode_41df00 {
    void **vtbl;               /* 0x00 */
    void *obj;                 /* 0x04 */
    RefNode_41df00 *next;      /* 0x08 */
    RefNode_41df00 *prev;      /* 0x0c */
};
_Static_assert(offsetof(RefNode_41df00, vtbl) == 0x00 &&
               offsetof(RefNode_41df00, obj) == 0x04 &&
               offsetof(RefNode_41df00, next) == 0x08 &&
               offsetof(RefNode_41df00, prev) == 0x0c &&
               sizeof(RefNode_41df00) == 0x10, "RefNode_41df00");

static void SaveRef_41df00(RefNode_41df00 *dst, RefNode_41df00 *src)
{
    if (dst != src) {
        CALL_THIS(GAME_VAR(uint32_t, 0x5da444), dst);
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
        (uint8_t *self, uint16_t *param_2, uint16_t *param_3))
{
    RefNode_41df00 local;
    RefNode_41df00 temp;
    RefNode_41df00 *slot;
    uint32_t tok;
    uint32_t kind;
    uint32_t side;
    uint32_t grp;
    uint32_t u7;

    local.obj = NULL;
    local.vtbl = (void **)ADDR(SharedRef_CardViewVtable);
    local.prev = NULL;
    local.next = NULL;

    tok = (uint32_t)*param_2;
    kind = tok & 0x3e;
    if (kind == 0x16) {
        side = tok & 1;
        {
            RefNode_41df00 *base =
                *(RefNode_41df00 **)(self + side * 0x460u + 4u);
            slot = base + ((tok >> 6) & 0xffu);
        }
        SaveRef_41df00(&local, slot);

        tok = (uint32_t)*param_2;
        side = tok & 1;
        grp = (tok >> 6) & 0xffu;
        {
            RefNode_41df00 *base =
                *(RefNode_41df00 **)(self + side * 0x460u + 4u);
            RefNode_41df00 *end =
                *(RefNode_41df00 **)(self + side * 0x460u + 8u);
            RefNode_41df00 *cur = base + grp + 1u;
            while (cur != end) {
                CALL(SharedRef_Assign, cur - 1, cur);
                cur++;
            }
        }
        {
            RefNode_41df00 *end =
                *(RefNode_41df00 **)(self + side * 0x460u + 8u);
            CALL(Vector_DestroyRefs, (uint8_t *)(end - 1), (uint8_t *)end);
        }
        {
            RefNode_41df00 *end =
                *(RefNode_41df00 **)(self + side * 0x460u + 8u);
            *(RefNode_41df00 **)(self + side * 0x460u + 8u) = end - 1;
        }
        tok = (uint32_t)*param_2;
        CALL(Hand_RemoveCardPos, tok & 1u, (tok >> 6) & 0xffu);
        CALL(CardViews_RenumberHands, self);
    } else if (kind < 0x0a && (tok & 0x3fc0u) >= 0x400u) {
        side = tok & 1u;
        slot = (RefNode_41df00 *)(self +
               (((tok >> 1) & 0x1fu) + 0x11u + side * 0x46u) * 0x10u);
        SaveRef_41df00(&local, slot);

        tok = (uint32_t)*param_2;
        side = tok & 1u;
        slot = (RefNode_41df00 *)(self +
               (((tok >> 1) & 0x1fu) + 0x11u + side * 0x46u) * 0x10u);
        CALL_THIS(((uint32_t *)slot->vtbl)[1], slot);
    } else {
        side = tok & 1u;
        if (kind < 0x14) {
            u7 = ((tok >> 6) & 0xffu) + ((tok >> 1) & 0x1fu);
        } else {
            u7 = (tok >> 1) & 0x1fu;
        }
        slot = (RefNode_41df00 *)(self +
               (u7 + 1u + side * 0x46u) * 0x10u);
        SaveRef_41df00(&local, slot);

        tok = (uint32_t)*param_2;
        kind = tok & 0x3e;
        side = tok & 1u;
        if (kind < 0x14) {
            u7 = ((tok >> 6) & 0xffu) + ((tok >> 1) & 0x1fu);
        } else {
            u7 = (tok >> 1) & 0x1fu;
        }
        slot = (RefNode_41df00 *)(self +
               (u7 + 1u + side * 0x46u) * 0x10u);
        CALL_THIS(((uint32_t *)slot->vtbl)[1], slot);
    }

    tok = (uint32_t)*param_3;
    kind = tok & 0x3e;
    if (kind == 0x16) {
        temp.vtbl = (void **)ADDR(SharedRef_CardViewVtable);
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

        side = (uint32_t)(*(uint8_t *)param_3) & 1u;
        CALL(Vector_PushCardView, self + side * 0x460u,
                  temp.vtbl, temp.obj, temp.next, temp.prev);

        side = (uint32_t)(*(uint8_t *)param_3) & 1u;
        CALL(Hand_AddCardPos, side);
        CALL(CardViews_RenumberHands, self);
    } else {
        if (kind < 0x0a && (tok & 0x3fc0u) >= 0x400u) {
            side = tok & 1u;
            slot = (RefNode_41df00 *)(self +
                   (((tok >> 1) & 0x1fu) + 0x11u + side * 0x46u) * 0x10u);
        } else {
            side = tok & 1u;
            if (kind < 0x14) {
                u7 = ((tok >> 6) & 0xffu) + ((tok >> 1) & 0x1fu);
            } else {
                u7 = (tok >> 1) & 0x1fu;
            }
            slot = (RefNode_41df00 *)(self +
                   (u7 + 1u + side * 0x46u) * 0x10u);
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
        CALL(CardView_MoveTo, obj, param_3);
        CALL(CardView_SnapToSpot, obj);
    }

    local.vtbl = (void **)ADDR(SharedRef_CardViewVtable);
    return CALL(SharedRef_Release, &local);
}
