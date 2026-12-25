#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t *vtbl;       /* 0x00 */
    void *obj;            /* 0x04 */
    SharedRef *next;      /* 0x08 */
    SharedRef *prev;      /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0x00
            && offsetof(SharedRef, obj) == 0x04
            && offsetof(SharedRef, next) == 0x08
            && offsetof(SharedRef, prev) == 0x0c, "SharedRef");

/* clears the shared-reference link and switches the object's vtable */
GAME_FN(0x444240, THISCALL, void, SharedRef_DestructSession, (SharedRef *self)) {
    self->vtbl = (uint32_t *)STR(0x5daf34, "pCD");

    SharedRef *next = self->next;
    if (next != NULL) {
        if (next == self) {
            if (self->obj != NULL) {
                uint32_t *vtbl = *(uint32_t **)self->obj;
                CALL_THIS(vtbl[0], self->obj, 1);
            }
        } else {
            SharedRef *prev = self->prev;
            next->prev = prev;

            SharedRef *prev2 = self->prev;
            SharedRef *next2 = self->next;
            prev2->next = next2;
        }
        self->prev = NULL;
        self->next = NULL;
    }

    self->obj = NULL;
    self->vtbl = (uint32_t *)ADDR(SharedRef_BaseVtable);
}
