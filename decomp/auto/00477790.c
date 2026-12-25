#include "../decomp.h"

/* releases a shared reference and resets both vtables of the object */
typedef struct SharedRefV SharedRefV;
struct SharedRefV {
    void **vtbl;        /* 0x00 */
    void **obj;         /* 0x04  object, whose vtable[0] is the deleting destructor */
    SharedRefV *next;   /* 0x08  NULL when not sharing */
    SharedRefV *prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRefV, obj) == 4 && offsetof(SharedRefV, next) == 8 && offsetof(SharedRefV, prev) == 0xc, "SharedRefV");

GAME_FN(0x477790, THISCALL, void, SharedRef_DestructBadge, (SharedRefV *self)) {
    self->vtbl = (void **)STR(0x5db7e4, "0}G");
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                CALL_THIS(((uint32_t *)*self->obj)[0], self->obj, 1);
            }
        } else {
            /* aligned(1): prev is re-read even if the first store clips it */
            typedef uint32_t __attribute__((may_alias, aligned(1))) link_t;
            FIELD(link_t, self->next, 0xc) = FIELD(link_t, self, 0xc);
            FIELD(link_t, FIELD(link_t, self, 0xc), 0x8) = FIELD(link_t, self, 0x8);
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = (void **)ADDR(SharedRef_BaseVtable);
}
