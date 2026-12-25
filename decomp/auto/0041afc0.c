#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;        /* 0x00 */
    void *obj;            /* 0x04 */
    SharedRef *next;      /* 0x08 */
    SharedRef *prev;      /* 0x0c */
};

typedef struct RefOwner {
    uint32_t vtbl;        /* 0x00 */
    SharedRef ref;        /* 0x04 */
} RefOwner;

_Static_assert(offsetof(SharedRef, vtbl) == 0x00 &&
               offsetof(SharedRef, obj) == 0x04 &&
               offsetof(SharedRef, next) == 0x08 &&
               offsetof(SharedRef, prev) == 0x0c &&
               offsetof(RefOwner, vtbl) == 0x00 &&
               offsetof(RefOwner, ref) == 0x04, "SharedRef layout");

/* Destructor for an owner containing a shared-reference subobject; releases the shared object and resets vtables */
GAME_FN(0x41afc0, THISCALL, void, TextLayoutRef_Destruct, (RefOwner *self)) {
    SharedRef *ref = &self->ref;

    ref->vtbl = ADDR(SharedRef_TextLayoutVtable);

    if (ref->next != 0) {
        if (ref->next == ref) {
            if (ref->obj != 0) {
                uint32_t fn = **(uint32_t **)ref->obj;
                CALL_THIS(fn, ref->obj, 1);
            }
        } else {
            ref->next->prev = ref->prev;
            ref->prev->next = ref->next;
        }
        ref->prev = 0;
        ref->next = 0;
    }

    ref->obj = 0;
    ref->vtbl = ADDR(SharedRef_BaseVtable);
    self->vtbl = ADDR(TextLayoutRef_BaseVtable);
}
