#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtable;   /* 0x00 */
    void *obj;         /* 0x04  object whose vtable[0] is the deleting destructor */
    SharedRef *next;   /* 0x08  NULL when not sharing */
    SharedRef *prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtable) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

/* detaches this shared-ref from its circular list (deleting the sole owner) and switches its vtable */
GAME_FN(0x490950, THISCALL, void, SharedRef_DestructAudioFactory, (SharedRef *self)) {
    self->vtable = ADDR(SharedRef_AudioFactoryVtable);
    SharedRef *nx = self->next;
    if (nx != NULL) {
        if (nx == self) {
            if (self->obj != NULL) {
                uint32_t *vt = *(uint32_t **)self->obj;
                CALL_THIS(vt[0], self->obj, 1);
            }
        } else {
            nx->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtable = ADDR(SharedRef_BaseVtable);
}
