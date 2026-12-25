#include "../decomp.h"

/* SharedRef destructor: releases the shared object (last owner deletes it) and sets the base vtable */
typedef struct SharedRef_477a00 SharedRef_477a00;
struct SharedRef_477a00 {
    uint32_t vtbl;              /* 0x00 */
    void **obj;                 /* 0x04  object whose vtable[0] is the deleting destructor */
    SharedRef_477a00 *next;     /* 0x08 */
    SharedRef_477a00 *prev;     /* 0x0c */
};
_Static_assert(offsetof(SharedRef_477a00, obj) == 4 && offsetof(SharedRef_477a00, next) == 8 && offsetof(SharedRef_477a00, prev) == 0xc, "SharedRef_477a00");

GAME_FN(0x477a00, THISCALL, void, SharedRef_DestructTile, (SharedRef_477a00 *self)) {
    self->vtbl = STR(0x5db7f8, "p}G");
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                CALL_THIS(((uint32_t *)*self->obj)[0], self->obj, 1);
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
