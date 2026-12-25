#include "../decomp.h"

typedef struct SRef SRef;
struct SRef {
    uint32_t vtbl;  /* 0x00 */
    void *obj;      /* 0x04 */
    SRef *next;     /* 0x08 */
    SRef *prev;     /* 0x0c */
};
_Static_assert(offsetof(SRef, obj) == 4 && offsetof(SRef, next) == 8 && offsetof(SRef, prev) == 0xc, "SRef");

static void SRef_CopyFrom_41d6c0(SRef *L, SRef *e) {
    if (L != e) {
        CALL_THIS(GAME_VAR(uint32_t, ADDR(CardViewRef_Vtable) + 0x4), L);
        if (e->next != NULL) {
            L->next = e;
            L->prev = e->prev;
            e->prev->next = L;
            e->prev = L;
        }
        L->obj = e->obj;
    }
}

static SRef *SRef_Slot_41d6c0(uint8_t *self, uint16_t w) {
    uint32_t idx;
    if ((w & 0x3e) < 0x14)
        idx = ((w >> 6) & 0xff) + ((w >> 1) & 0x1f);
    else
        idx = (w >> 1) & 0x1f;
    return (SRef *)(self + (idx + 1 + (w & 1) * 0x46) * 16);
}

/* moves/copies a card slot reference between slots according to two packed location words */
GAME_FN(0x41d6c0, THISCALL, void, CardViews_Move, (uint8_t *self, uint16_t *p2, uint16_t *p3)) {
    SRef *L = (SRef *)((uint8_t *)guest_frame() + 0x14);
    SRef *e;
    uint16_t w;

    L->obj = NULL;
    L->vtbl = ADDR(CardViewRef_Vtable);
    L->prev = NULL;
    L->next = NULL;

    w = *p2;
    if ((w & 0x3e) == 0x16) {
        uint32_t side = w & 1;
        uint32_t idx = (w >> 6) & 0xff;
        e = (SRef *)((uint8_t *)FIELD(uint32_t, self, side * 0x460 + 4) + idx * 16);
        SRef_CopyFrom_41d6c0(L, e);

        side = w & 1;
        idx = (w >> 6) & 0xff;
        {
            uint8_t *vec = self + side * 0x460;
            uint8_t *p = (uint8_t *)FIELD(uint32_t, vec, 4) + idx * 16 + 0x10;
            uint8_t *end = (uint8_t *)FIELD(uint32_t, vec, 8);
            while (p != end) {
                CALL(SharedRef_Assign, p - 0x10, p);
                p += 0x10;
            }
            end = (uint8_t *)FIELD(uint32_t, vec, 8);
            CALL_THIS(AT_Vector_DestroyRefs, vec, end - 0x10, end);
            FIELD(uint32_t, vec, 8) = (uint32_t)(FIELD(uint32_t, vec, 8) - 0x10);
        }
        CALL(Hand_RemoveCardPos, (uint32_t)(w & 1), (uint32_t)((w >> 6) & 0xff));
        CALL(CardViews_RenumberHands, self);
    } else if ((w & 0x3e) < 10 && (w & 0x3fc0) >= 0x400) {
        e = (SRef *)(self + (((w >> 1) & 0x1f) + 0x11 + (uint32_t)(w & 1) * 0x46) * 16);
        SRef_CopyFrom_41d6c0(L, e);
        e = (SRef *)(self + (((w >> 1) & 0x1f) + 0x11 + (uint32_t)(w & 1) * 0x46) * 16);
        CALL_THIS(((uint32_t *)e->vtbl)[1], e);
    } else {
        e = SRef_Slot_41d6c0(self, w);
        SRef_CopyFrom_41d6c0(L, e);
        e = SRef_Slot_41d6c0(self, w);
        CALL_THIS(((uint32_t *)e->vtbl)[1], e);
    }

    w = *p3;
    if ((w & 0x3e) == 0x16) {
        uint32_t v[4];
        SRef *Tslot = (SRef *)((uint8_t *)guest_frame() - 0x10);
        v[0] = ADDR(CardViewRef_Vtable);
        if (L->next != NULL) {
            v[2] = (uint32_t)L;
            v[3] = (uint32_t)L->prev;
            L->prev->next = Tslot;
            L->prev = Tslot;
        } else {
            v[2] = 0;
            v[3] = 0;
        }
        v[1] = (uint32_t)L->obj;
        CALL(Vector_PushCardView, self + (*(uint8_t *)p3 & 1) * 0x460, v[0], v[1], v[2], v[3]);
        CALL(Hand_AddCardPos, (uint32_t)(*(uint8_t *)p3 & 1));
        CALL(CardViews_RenumberHands, self);
    } else {
        if ((w & 0x3e) < 10 && (w & 0x3fc0) >= 0x400) {
            e = (SRef *)(self + (((w >> 1) & 0x1f) + 0x11 + (uint32_t)(w & 1) * 0x46) * 16);
        } else {
            e = SRef_Slot_41d6c0(self, w);
        }
        if (e != L) {
            CALL_THIS(((uint32_t *)e->vtbl)[1], e);
            if (L->next != NULL) {
                e->next = L;
                e->prev = L->prev;
                L->prev->next = e;
                L->prev = e;
            }
            e->obj = L->obj;
        }
    }

    CALL(CardView_MoveTo, L->obj, p3);

    L->vtbl = ADDR(CardViewRef_Vtable);
    if (L->next != NULL) {
        if (L->next == L) {
            if (L->obj != NULL) {
                CALL_THIS(((uint32_t *)*(uint32_t *)L->obj)[0], L->obj, 1);
            }
        } else {
            L->next->prev = L->prev;
            L->prev->next = L->next;
        }
    }
}
