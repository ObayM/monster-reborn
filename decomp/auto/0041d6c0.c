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
        CALL_THIS(GAME_VAR(uint32_t, 0x5da444), L);
        if (e->next != NULL) {
            L->next = e;
            L->prev = e->prev;
            e->prev->next = L;
            e->prev = L;
        }
        L->obj = e->obj;
    }
}

static uint32_t SRef_NormalSlot_41d6c0(uint16_t w) {
    uint32_t idx;
    if ((w & 0x3e) < 0x14)
        idx = ((w >> 6) & 0xff) + ((w >> 1) & 0x1f);
    else
        idx = (w >> 1) & 0x1f;
    return idx + 1 + (uint32_t)(w & 1) * 0x46;
}

/* moves/copies a slot reference between two packed card-location words */
GAME_FN(0x41d6c0, THISCALL, void, sub_41d6c0, (uint8_t *self, uint16_t *p2, uint16_t *p3)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    SRef *L = (SRef *)(frame + 0x14);
    uint16_t w;

    L->obj = NULL;
    L->vtbl = 0x5da440;
    L->prev = NULL;
    L->next = NULL;

    w = *p2;
    if ((w & 0x3e) == 0x16) {
        uint32_t side, idx;
        SRef *e;
        uint8_t *vec, *base, *p, *end;

        side = (uint32_t)(w & 1);
        idx = (uint32_t)((w >> 6) & 0xff);
        base = (uint8_t *)FIELD(uint32_t, self, side * 0x460 + 4);
        e = (SRef *)(base + idx * 0x10);
        SRef_CopyFrom_41d6c0(L, e);

        w = *p2;
        side = (uint32_t)(w & 1);
        idx = (uint32_t)((w >> 6) & 0xff);
        vec = self + side * 0x460;
        base = (uint8_t *)FIELD(uint32_t, vec, 4);
        p = base + idx * 0x10 + 0x10;
        end = (uint8_t *)FIELD(uint32_t, vec, 8);

        if (p != end) {
            FIELD(uint32_t, frame, 0x10) = (uint32_t)(p - 0x10);
            do {
                uint32_t cur = FIELD(uint32_t, frame, 0x10);
                CALL_THIS(0x4433f0, (SRef *)cur, (SRef *)p);
                p += 0x10;
                cur += 0x10;
                FIELD(uint32_t, frame, 0x10) = cur;
            } while (p != end);
        }

        end = (uint8_t *)FIELD(uint32_t, vec, 8);
        CALL_STD(0x478450, end - 0x10, end);
        end = (uint8_t *)FIELD(uint32_t, vec, 8);
        FIELD(uint32_t, vec, 8) = (uint32_t)(end - 0x10);

        w = *p2;
        CALL_CDECL(0x45c840, (uint32_t)(w & 1), (uint32_t)((w >> 6) & 0xff));
        CALL_THIS(0x41e360, self);
    } else if (((w & 0x3e) < 10) && ((w & 0x3fc0) >= 0x400)) {
        uint32_t side, idx, slot;
        SRef *e;

        side = (uint32_t)(w & 1);
        idx = (uint32_t)((w >> 1) & 0x1f);
        slot = idx + 0x11 + side * 0x46;
        e = (SRef *)(self + slot * 0x10);
        SRef_CopyFrom_41d6c0(L, e);

        w = *p2;
        side = (uint32_t)(w & 1);
        idx = (uint32_t)((w >> 1) & 0x1f);
        slot = idx + 0x11 + side * 0x46;
        e = (SRef *)(self + slot * 0x10);
        CALL_THIS(((uint32_t *)e->vtbl)[1], e);
    } else {
        uint32_t slot;
        SRef *e;

        slot = SRef_NormalSlot_41d6c0(w);
        e = (SRef *)(self + slot * 0x10);
        SRef_CopyFrom_41d6c0(L, e);

        w = *p2;
        slot = SRef_NormalSlot_41d6c0(w);
        e = (SRef *)(self + slot * 0x10);
        CALL_THIS(((uint32_t *)e->vtbl)[1], e);
    }

    w = *p3;
    if ((w & 0x3e) == 0x16) {
        SRef *T = (SRef *)(frame - 0x10);
        uint32_t v0, v1, v2, v3, side;

        FIELD(uint32_t, frame, 0x34) = (uint32_t)T;
        T->vtbl = 0x5da440;
        if (L->next != NULL) {
            T->next = L;
            T->prev = L->prev;
            L->prev->next = T;
            L->prev = T;
        } else {
            T->next = NULL;
            T->prev = NULL;
        }
        T->obj = L->obj;

        v0 = T->vtbl;
        v1 = (uint32_t)T->obj;
        v2 = (uint32_t)T->next;
        v3 = (uint32_t)T->prev;

        side = (uint32_t)(*(uint8_t *)p3 & 1);
        CALL_THIS(0x41e990, self + side * 0x460, v0, v1, v2, v3);
        CALL_CDECL(0x45c640, (uint32_t)(*(uint8_t *)p3 & 1));
        CALL_THIS(0x41e360, self);
    } else {
        uint32_t side, idx, slot;
        SRef *e;

        if (((w & 0x3e) < 10) && ((w & 0x3fc0) >= 0x400)) {
            side = (uint32_t)(w & 1);
            idx = (uint32_t)((w >> 1) & 0x1f);
            slot = idx + 0x11 + side * 0x46;
        } else {
            slot = SRef_NormalSlot_41d6c0(w);
        }
        e = (SRef *)(self + slot * 0x10);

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

    CALL_THIS(0x4189d0, (uint8_t *)L->obj, p3);
    L->vtbl = 0x5da440;
    if (L->next != NULL) {
        if (L->next == L) {
            if (L->obj != NULL) {
                uint32_t vtp = *(uint32_t *)L->obj;
                uint32_t fn = *(uint32_t *)vtp;
                CALL_THIS(fn, L->obj, 1);
            }
        } else {
            L->next->prev = L->prev;
            L->prev->next = L->next;
        }
    }
}
