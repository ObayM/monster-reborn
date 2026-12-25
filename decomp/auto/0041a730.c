#include "../decomp.h"

/* destructor for a shared-reference node: unlinks itself, releases the shared object, switches to the base vtable */
typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;        /* 0x00 */
    void *obj;          /* 0x04  object, whose vtable[0] is the deleting destructor */
    SharedRef *next;    /* 0x08  NULL when not sharing */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x41a730, THISCALL, void, SharedRef_DestructCardPicture, (SharedRef *self)) {
    self->vtbl = (void **)ADDR(SharedRef_CardPictureVtable);
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                CALL_THIS(((uint32_t *)*(uint32_t *)self->obj)[0], self->obj, 1);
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
