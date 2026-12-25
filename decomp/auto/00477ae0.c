#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;      /* 0x00 */
    SharedRef *obj;     /* 0x04  object, whose vtable[0] is the deleting destructor */
    SharedRef *next;    /* 0x08 */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

/* destructor of a shared-ref node: unlinks from the ring and resets the object/vtable fields */
GAME_FN(0x477ae0, THISCALL, void, SharedRef_DestructSideBalance, (SharedRef *self)) {
    uint32_t vt;

    self->vtbl = ADDR(SharedRef_SideBalanceVtable);
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                vt = *(uint32_t *)self->obj;
                CALL_THIS(*(uint32_t *)vt, self->obj, 1);
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(SharedRef_BaseVtable);
}
