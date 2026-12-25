#include "../decomp.h"

/* destructor-style cleanup of a shared reference: unlinks from circular list, releases the object, restores base vtable */
typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;        /* 0x00 */
    void **obj;         /* 0x04  object, whose vtable[0] is the deleting destructor */
    SharedRef *next;    /* 0x08  NULL when not sharing */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x442fd0, THISCALL, void, SharedRef_DestructButton, (SharedRef *self)) {
    self->vtbl = (void **)ADDR(ButtonRef_Vtable);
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
    self->vtbl = (void **)ADDR(SharedRef_BaseVtable);
}
