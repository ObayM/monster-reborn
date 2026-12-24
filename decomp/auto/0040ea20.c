#include "../decomp.h"

/* tears down a shared-reference pointer: unlinks from the sharing ring or deletes the sole object, then switches vtables */
typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;     /* 0x00 */
    void **obj;      /* 0x04  object, whose vtable[1] is the deleting destructor */
    SharedRef *next; /* 0x08 */
    SharedRef *prev; /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x40ea20, THISCALL, void, SharedRef_Destroy_40ea20, (SharedRef *self)) {
    SharedRef *puVar1;
    self->vtbl = (void **)0x5da558;
    puVar1 = self->next;
    if (puVar1 != NULL) {
        if (puVar1 == self) {
            if (self->obj != NULL) {
                CALL_THIS(((uint32_t *)*self->obj)[1], self->obj, 1);
            }
        } else {
            puVar1->prev = self->prev;
            self->prev->next = puVar1;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = (void **)0x5da448;
}
