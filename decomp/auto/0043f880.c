#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;      /* 0x00 */
    uint32_t obj;       /* 0x04 */
    SharedRef *next;    /* 0x08 */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0, "SharedRef.vtbl");
_Static_assert(offsetof(SharedRef, obj) == 4, "SharedRef.obj");
_Static_assert(offsetof(SharedRef, next) == 8, "SharedRef.next");
_Static_assert(offsetof(SharedRef, prev) == 0xc, "SharedRef.prev");

typedef struct RefWrapper RefWrapper;
struct RefWrapper {
    uint32_t vtbl;      /* 0x00 */
    SharedRef ref;      /* 0x04 */
};
_Static_assert(offsetof(RefWrapper, vtbl) == 0, "RefWrapper.vtbl");
_Static_assert(offsetof(RefWrapper, ref) == 4, "RefWrapper.ref");

/* Holds a reference to the default text style. */
GAME_FN(0x43f880, THISCALL, RefWrapper *, TextStyle_ConstructHolder, (RefWrapper *self)) {
    SharedRef *inner = &self->ref;

    inner->obj = 0;
    inner->vtbl = ADDR(SharedRef_TextLayoutVtable);
    inner->prev = 0;
    inner->next = 0;
    self->vtbl = ADDR(TextLayoutRef_Vtable);

    volatile SharedRef temp = {0, 0, 0, 0};
    uint32_t globalObj = TextLayout_Factory;
    uint32_t gvtable = *(uint32_t *)globalObj;
    SharedRef *src = (SharedRef *)CALL_THIS(*(uint32_t *)(gvtable + 4), globalObj, (SharedRef *)&temp);

    if (inner != src) {
        CALL_THIS(*(uint32_t *)(inner->vtbl + 4), inner);
        if (src->next != 0) {
            inner->next = src;
            inner->prev = src->prev;
            SharedRef *sprev = src->prev;
            sprev->next = inner;
            src->prev = inner;
        }
        inner->obj = src->obj;
    }

    temp.vtbl = ADDR(SharedRef_TextLayoutVtable);

    SharedRef *tnext = temp.next;
    if (tnext != 0) {
        if (tnext == (SharedRef *)&temp) {
            uint32_t tobj = temp.obj;
            if (tobj != 0) {
                uint32_t ovtbl = *(uint32_t *)tobj;
                CALL_THIS(*(uint32_t *)ovtbl, tobj, 1);
            }
        } else {
            SharedRef *tprev = temp.prev;
            tnext->prev = tprev;
            SharedRef *tprev2 = temp.prev;
            SharedRef *tnext2 = temp.next;
            tprev2->next = tnext2;
        }
    }

    return self;
}
