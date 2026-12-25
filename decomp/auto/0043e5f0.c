#include "../decomp.h"

/* Fetches a shared reference, extracts a position from its object, converts two grid indices and checks a cell. */
typedef struct SmartRef SmartRef;
struct SmartRef {
    uint32_t vtbl;   /* 0x00 */
    uint32_t obj;    /* 0x04 */
    SmartRef *next;  /* 0x08 */
    SmartRef *prev;  /* 0x0c */
};
_Static_assert(offsetof(SmartRef, vtbl) == 0 && offsetof(SmartRef, obj) == 4 &&
               offsetof(SmartRef, next) == 8 && offsetof(SmartRef, prev) == 0xc, "SmartRef");

typedef struct Self Self;
struct Self {
    uint32_t vtbl;        /* 0x00 */
    uint8_t pad0[0x10];   /* 0x04 */
    uint32_t f14;         /* 0x14 */
    uint32_t f18;         /* 0x18 */
    uint32_t f1c;         /* 0x1c */
    uint32_t f20;         /* 0x20 */
    uint8_t pad1[0x0c];   /* 0x24 */
    uint32_t f30;         /* 0x30 */
};
_Static_assert(offsetof(Self, vtbl) == 0 && offsetof(Self, f14) == 0x14 &&
               offsetof(Self, f18) == 0x18 && offsetof(Self, f1c) == 0x1c &&
               offsetof(Self, f20) == 0x20 && offsetof(Self, f30) == 0x30, "Self");

static int32_t Div2Signed(uint32_t x) {
    uint32_t adj = x + (x >> 31);
    return (int32_t)((adj >> 1) | (adj & 0x80000000u));
}

GAME_FN(0x43e5f0, THISCALL, uint32_t, DialogButton_HitTest, (Self *self)) {
    SmartRef ref;
    uint32_t v0c, v08, v10, v14;
    uint32_t r1, obj;
    uint32_t idx1, idx2;
    uint32_t edi;

    r1 = CALL_THIS(*(uint32_t *)(self->vtbl + 0x24), self, &ref);
    obj = *(uint32_t *)(r1 + 4);
    CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 4), (void *)obj, &v0c, &v08);

    ref.vtbl = ADDR(SharedRef_MouseVtable);
    if (ref.next != NULL) {
        if (ref.next == &ref) {
            if (ref.obj != 0) {
                uint32_t o = ref.obj;
                CALL_THIS(*(uint32_t *)(*(uint32_t *)o + 0x24), (void *)o, 1);
            }
        } else {
            ref.next->prev = ref.prev;
            ref.prev->next = ref.next;
        }
    }

    edi = DialogButton_Pictures;

    idx1 = self->f30 << 2;
    {
        uint32_t conv = *(uint32_t *)(edi + 0x50);
        CALL_THIS(*(uint32_t *)(*(uint32_t *)conv), (void *)conv, &idx1);
    }
    CALL_THIS(*(uint32_t *)(*(uint32_t *)edi + 8), (void *)edi, idx1, 0xffffffffu);
    *(uint32_t *)(*(uint32_t *)(edi + 0x28) + idx1 * 4) = 0;
    {
        uint32_t cell = *(uint32_t *)(*(uint32_t *)(edi + 0x60) + idx1 * 8 + 4);
        CALL_THIS(*(uint32_t *)(*(uint32_t *)cell + 0x38), (void *)cell, &v10, &v14);
    }

    {
        int32_t halfA = Div2Signed(v10);
        uint32_t newc = v0c + (uint32_t)halfA - self->f18 - self->f14;
        int32_t halfB = Div2Signed(v14);
        uint32_t newd;
        v0c = newc;
        newd = v08 + (uint32_t)halfB - self->f20 - self->f1c;
        v08 = newd;
    }

    edi = DialogButton_Pictures;

    idx2 = self->f30 << 2;
    {
        uint32_t conv = *(uint32_t *)(edi + 0x50);
        CALL_THIS(*(uint32_t *)(*(uint32_t *)conv), (void *)conv, &idx2);
    }
    CALL_THIS(*(uint32_t *)(*(uint32_t *)edi + 8), (void *)edi, idx2, 0xffffffffu);
    *(uint32_t *)(*(uint32_t *)(edi + 0x28) + idx2 * 4) = 0;
    {
        uint32_t cell = *(uint32_t *)(*(uint32_t *)(edi + 0x60) + idx2 * 8 + 4);
        uint32_t ret = CALL_THIS(*(uint32_t *)(*(uint32_t *)cell + 0x6c), (void *)cell, v0c, v08);
        return ret != 0 ? 1u : 0u;
    }
}
