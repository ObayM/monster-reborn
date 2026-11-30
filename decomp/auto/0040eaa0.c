#include "../decomp.h"

/* shared-pointer style ref on a circular list; last one to release deletes the object via vtable[1] */
typedef struct SharedRef2 SharedRef2;
struct SharedRef2 {
    void **vtbl;         /* 0x00 */
    void **obj;          /* 0x04 */
    SharedRef2 *next;    /* 0x08 */
    SharedRef2 *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef2, obj) == 4 && offsetof(SharedRef2, next) == 8 && offsetof(SharedRef2, prev) == 0xc, "SharedRef2");

GAME_FN(0x40eaa0, THISCALL, void, SharedRef_Release_40eaa0, (SharedRef2 *self)) {
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                CALL_THIS(((uint32_t *)*self->obj)[1], self->obj, 1);
                self->prev = NULL; self->next = NULL; self->obj = NULL;
                return;
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL; self->next = NULL;
    }
    self->obj = NULL;
}
