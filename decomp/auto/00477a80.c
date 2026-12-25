#include "../decomp.h"

/* destructor for a shared-reference object on a circular list; sets vtable, unlinks, frees obj if last */
typedef struct SharedRef2 SharedRef2;
struct SharedRef2 {
    void *vtbl;         /* 0x00 */
    void *obj;          /* 0x04 */
    SharedRef2 *next;   /* 0x08 */
    SharedRef2 *prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRef2, obj) == 4 && offsetof(SharedRef2, next) == 8 && offsetof(SharedRef2, prev) == 0xc, "SharedRef2");

GAME_FN(0x477a80, THISCALL, void, SharedRef_DestructArray, (SharedRef2 *self)) {
    SharedRef2 *n = self->next;
    self->vtbl = (void *)ADDR(SharedRef_ArrayVtable);
    if (n) {
        if (n == self) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            self->vtbl = (void *)ADDR(SharedRef_BaseVtable);
            return;
        }
        n->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = (void *)ADDR(SharedRef_BaseVtable);
}
