/* SharedRef: a reference-sharing pointer. All SharedRefs that point at the same object sit on one
 * circular list; whichever lets go last deletes the object. */
#include "decomp.h"

struct Object { void (THISCALL **vtbl)(struct Object *self, int flags); };   /* [0] = deleting destructor */

typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;            /* 0x00 */
    struct Object *obj;     /* 0x04 */
    SharedRef *next;        /* 0x08  NULL when not sharing */
    SharedRef *prev;        /* 0x0c */
};

THISCALL void SharedRef_Release(SharedRef *self) {
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                self->obj->vtbl[0](self->obj, 1);
                self->prev = NULL;
                self->next = NULL;
                self->obj = NULL;
                return;
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
}
HOOK(0x443050, SharedRef_Release);

THISCALL SharedRef *SharedRef_Assign(SharedRef *self, SharedRef *other) {
    if (self != other) {
        ((void (THISCALL *)(SharedRef *))self->vtbl[1])(self);   /* virtual release */
        if (other->next) {
            self->next = other;
            self->prev = other->prev;
            other->prev->next = self;
            other->prev = self;
        }
        self->obj = other->obj;
    }
    return self;
}
HOOK(0x4433f0, SharedRef_Assign);
