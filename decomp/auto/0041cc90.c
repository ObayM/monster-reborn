#include "../decomp.h"

/* shared-ref destructor: sets vtable, releases from circular share list (deleting object if last), resets vtable to base */
typedef struct SharedRef_41cc90 SharedRef_41cc90;
struct SharedRef_41cc90 {
    void **vtbl;                /* 0x00 */
    void **obj;                 /* 0x04 */
    SharedRef_41cc90 *next;     /* 0x08 */
    SharedRef_41cc90 *prev;     /* 0x0c */
};
_Static_assert(offsetof(SharedRef_41cc90, obj) == 4 && offsetof(SharedRef_41cc90, next) == 8 && offsetof(SharedRef_41cc90, prev) == 0xc, "SharedRef_41cc90");

GAME_FN(0x41cc90, THISCALL, void, SharedRef_DestructTextLayout, (SharedRef_41cc90 *self)) {
    self->vtbl = (void **)ADDR(SharedRef_TextLayoutVtable);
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
