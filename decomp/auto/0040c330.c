#include "../decomp.h"

/* SharedRef destructor: sets vtable, releases shared object from circular list, resets vtable to base */
typedef struct SharedRef_40c330 SharedRef_40c330;
struct SharedRef_40c330 {
    void **vtbl;                 /* 0x00 */
    void **obj;                  /* 0x04 */
    SharedRef_40c330 *next;      /* 0x08 */
    SharedRef_40c330 *prev;      /* 0x0c */
};
_Static_assert(offsetof(SharedRef_40c330, obj) == 4 && offsetof(SharedRef_40c330, next) == 8 && offsetof(SharedRef_40c330, prev) == 0xc, "SharedRef_40c330");

GAME_FN(0x40c330, THISCALL, void, SharedRef_DestructCardView, (SharedRef_40c330 *self)) {
    self->vtbl = (void **)ADDR(SharedRef_CardViewVtable);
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
