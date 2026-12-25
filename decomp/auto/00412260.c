#include "../decomp.h"

/* SharedRef destructor: leaves the circular share list, deleting the object if it was the last holder */
typedef struct SharedRef_412260 SharedRef_412260;
struct SharedRef_412260 {
    void **vtbl;                 /* 0x00 */
    void **obj;                  /* 0x04 */
    SharedRef_412260 *next;      /* 0x08 */
    SharedRef_412260 *prev;      /* 0x0c */
};
_Static_assert(offsetof(SharedRef_412260, obj) == 4 && offsetof(SharedRef_412260, next) == 8 && offsetof(SharedRef_412260, prev) == 0xc, "SharedRef_412260");

GAME_FN(0x412260, THISCALL, void, SharedRef_DestructLayer, (SharedRef_412260 *self)) {
    self->vtbl = (void **)ADDR(SharedRef_LayerVtable);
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
