#include "../decomp.h"

typedef struct SharedRef2 SharedRef2;
struct SharedRef2 {
    uint32_t vtbl;       /* 0x00 */
    void **obj;          /* 0x04 */
    SharedRef2 *next;    /* 0x08 */
    SharedRef2 *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef2, obj) == 4 && offsetof(SharedRef2, next) == 8 && offsetof(SharedRef2, prev) == 0xc, "SharedRef2");

/* destructor of a shared-ownership pointer on a circular list; last holder deletes the object */
GAME_FN(0x40c240, THISCALL, void, SharedRef_DestructEffect, (SharedRef2 *self)) {
    self->vtbl = ADDR(SharedRef_EffectVtable);
    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != NULL) {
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
