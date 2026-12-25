#include "../decomp.h"

/* destructor of a shared-reference object: sets vtable, releases its object (deleting via Mem_Free if last on the circular list), then resets vtable to base */
typedef struct SharedRefB SharedRefB;
struct SharedRefB {
    uint32_t vtbl;      /* 0x00 */
    uint32_t obj;       /* 0x04 */
    SharedRefB *next;   /* 0x08 */
    SharedRefB *prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRefB, obj) == 4 && offsetof(SharedRefB, next) == 8 && offsetof(SharedRefB, prev) == 0xc, "SharedRefB");

GAME_FN(0x47c240, THISCALL, void, SharedRef_DestructTextFactory, (SharedRefB *self)) {
    SharedRefB *n = self->next;
    self->vtbl = ADDR(SharedRef_TextFactoryVtable);
    if (n != NULL) {
        if (n == self) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = 0;
            self->vtbl = ADDR(SharedRef_BaseVtable);
            return;
        }
        n->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = 0;
    self->vtbl = ADDR(SharedRef_BaseVtable);
}
