#include "../decomp.h"

/* Resets a shared-reference node base: unlinks from a shared list or releases the object, then restores base vtable */
typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;     /* 0x00 */
    uint32_t obj;    /* 0x04 */
    SharedRef *next; /* 0x08 */
    SharedRef *prev; /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x4122e0, THISCALL, void, SharedRef_DestructSceneFactory, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = (void **)STR(0x5da670, " 'A");
    if (next != NULL) {
        if (next == self) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = 0;
            self->vtbl = (void **)ADDR(SharedRef_BaseVtable);
            return;
        }
        next->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = 0;
    self->vtbl = (void **)ADDR(SharedRef_BaseVtable);
}
