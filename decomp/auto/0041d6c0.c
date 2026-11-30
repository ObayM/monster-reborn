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

static SRef *SRef_Slot_41d6c0(uint8_t *self, uint16_t w) {
    uint32_t idx;
    if ((w & 0x3e) < 0x14)
        idx = ((w >> 6) & 0xff) + ((w >> 1) & 0x1f);
    else
        idx = (w >> 1) & 0x1f;
    return (SRef *)(self + (idx + 1 + (w & 1) * 0x46) * 16);
}

/* moves/copies a card slot reference between slots according to two packed location words */
GAME_FN(0x41d6c0, THISCALL, void, sub_41d6c0, (uint8_t *self, uint16_t *p2, uint16_t *p3)) {
    SRef L;
    SRef *e;
    uint16_t w;
    L.vtbl = 0x5da440;
    L.obj = NULL;
    L.next = NULL;
    L.prev = NULL;

    w = *p2;
    if ((w & 0x3e) == 0x16) {
        uint32_t side = w & 1;
        uint32_t idx = (w >> 6) & 0xff;
        e = (SRef *)((uint8_t *)FIELD(uint32_t, self, side * 0x460 + 4) + idx * 16);
        SRef_CopyFrom_41d6c0(&L, e);

        w = *p2;
        side = w & 1;
        idx = (w >> 6) & 0xff;
        {
            uint8_t *vec = self + side * 0x460;
            uint8_t *p = (uint8_t *)FIELD(uint32_t, vec, 4) + idx * 16 + 0x10;
            uint8_t *end = (uint8_t *)FIELD(uint32_t, vec, 8);
            while (p != end) {
                CALL_THIS(0x4433f0, p - 0x10, p);
                p += 0x10;
            }
            end = (uint8_t *)FIELD(uint32_t, vec, 8);
            CALL_THIS(0x478450, vec, end - 0x10, end);
            FIELD(uint32_t, vec, 8) = (uint32_t)(FIELD(uint32_t, vec, 8) - 0x10);
        }
        w = *p2;
        CALL_CDECL(0x45c840, (uint32_t)(w & 1), (uint32_t)((w >> 6) & 0xff));
        CALL_THIS(0x41e360, self);
    } else if ((w & 0x3e) < 10 && (w & 0x3fc0) >= 0x400) {
        e = (SRef *)(self + (((w >> 1) & 0x1f) + 0x11 + (uint32_t)(w & 1) * 0x46) * 16);
        SRef_CopyFrom_41d6c0(&L, e);
        w = *p2;
        e = (SRef *)(self + (((w >> 1) & 0x1f) + 0x11 + (uint32_t)(w & 1) * 0x46) * 16);
        CALL_THIS(((uint32_t *)e->vtbl)[1], e);
    } else {
        e = SRef_Slot_41d6c0(self, w);
        SRef_CopyFrom_41d6c0(&L, e);
        e = SRef_Slot_41d6c0(self, *p2);
        CALL_THIS(((uint32_t *)e->vtbl)[1], e);
    }

    w = *p3;
    if ((w & 0x3e) == 0x16) {
        SRef T;
        T.vtbl = 0x5da440;
        if (L.next != NULL) {
            T.next = &L;
            T.prev = L.prev;
            L.prev->next = &T;
            L.prev = &T;
        } else {
            T.next = NULL;
            T.prev = NULL;
        }
        T.obj = L.obj;
        CALL_THIS(0x41e990, self + (*(uint8_t *)p3 & 1) * 0x460,
                  T.vtbl, (uint32_t)T.obj, (uint32_t)T.next, (uint32_t)T.prev);
        CALL_CDECL(0x45c640, (uint32_t)(*(uint8_t *)p3 & 1));
        CALL_THIS(0x41e360, self);
    } else {
        int skip = 0;
        if ((w & 0x3e) < 10 && (w & 0x3fc0) >= 0x400) {
            e = (SRef *)(self + (((w >> 1) & 0x1f) + 0x11 + (uint32_t)(w & 1) * 0x46) * 16);
        } else {
            e = SRef_Slot_41d6c0(self, w);
        }
        if (e == &L) {
            skip = 1;
        } else {
            CALL_THIS(((uint32_t *)e->vtbl)[1], e);
            if (L.next != NULL) {
                e->next = &L;
                e->prev = L.prev;
                L.prev->next = e;
                L.prev = e;
            }
            e->obj = L.obj;
        }
        (void)skip;
    }

    CALL_THIS(0x4189d0, L.obj, p3);
    L.vtbl = 0x5da440;
    if (L.next != NULL) {
        if (L.next == &L) {
            if (L.obj != NULL) {
                CALL_THIS(((uint32_t *)*(uint32_t *)L.obj)[0], L.obj, 1);
            }
        } else {
            L.next->prev = L.prev;
            L.prev->next = L.next;
        }
    }
}
