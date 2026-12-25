#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vftable;        /* 0x00 */
    void *obj;               /* 0x04 */
    SharedRef *next;         /* 0x08 */
    SharedRef *prev;         /* 0x0c */
};

typedef struct RefOwner RefOwner;
struct RefOwner {
    uint32_t vftable;        /* 0x00 */
    SharedRef ref;           /* 0x04 */
};

_Static_assert(offsetof(SharedRef, vftable) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");
_Static_assert(offsetof(RefOwner, vftable) == 0 && offsetof(RefOwner, ref) == 4, "RefOwner");

/* switches vtables and releases the embedded shared-object reference */
GAME_FN(0x41c3b0, THISCALL, void, ScrollBar_DestructCore, (RefOwner *self)) {
    SharedRef *ref;

    self->vftable = ADDR(Control_Vtable);
    ref = &self->ref;
    ref->vftable = ADDR(SharedRef_MouseVtable);

    if (ref->next != NULL) {
        if (ref->next == ref) {
            if (ref->obj != NULL) {
                uint32_t *vtbl = *(uint32_t **)ref->obj;
                uint32_t fn = vtbl[0x24 / 4];
                CALL_THIS(fn, ref->obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }

    ref->obj = NULL;
    ref->vftable = ADDR(SharedRef_BaseVtable);
}
