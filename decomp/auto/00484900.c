#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;   /* 0x00 */
    void *obj;       /* 0x04 */
    SharedRef *next; /* 0x08 */
    SharedRef *prev; /* 0x0c */
};

typedef struct SharedRefHolder SharedRefHolder;
struct SharedRefHolder {
    uint32_t vtbl;   /* 0x00 */
    SharedRef ref;   /* 0x04 */
};

_Static_assert(offsetof(SharedRef, vtbl) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");
_Static_assert(offsetof(SharedRefHolder, vtbl) == 0 && offsetof(SharedRefHolder, ref) == 4, "SharedRefHolder");

/* resets vtables and detaches the embedded shared reference, deleting its object if it is the last owner */
GAME_FN(0x484900, THISCALL, void, VolumeSlider_Destruct, (SharedRefHolder *self)) {
    SharedRef *ref = &self->ref;
    SharedRef *next;

    self->vtbl = ADDR(Control_Vtable);
    ref->vtbl = ADDR(SharedRef_MouseVtable);

    next = ref->next;
    if (next != NULL) {
        if (next == ref) {
            void *obj = ref->obj;
            if (obj != NULL) {
                uint32_t vtbl = *(uint32_t *)obj;
                CALL_THIS(((uint32_t *)vtbl)[0x24 / 4], obj, 1);
            }
        } else {
            SharedRef *prev2;
            SharedRef *next2;
            next->prev = ref->prev;
            prev2 = ref->prev;
            next2 = ref->next;
            prev2->next = next2;
        }
        ref->prev = NULL;
        ref->next = NULL;
    }

    ref->obj = NULL;
    ref->vtbl = ADDR(SharedRef_BaseVtable);
}
