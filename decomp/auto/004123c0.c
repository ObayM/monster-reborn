#include "../decomp.h"

/* shared-pointer style ref release on a circular list; the last holder destroys the object via vtable slot 7 */
typedef struct SharedRef412 SharedRef412;
struct SharedRef412 {
    void **vtbl;            /* 0x00 */
    void **obj;             /* 0x04 */
    SharedRef412 *next;     /* 0x08 */
    SharedRef412 *prev;     /* 0x0c */
};
_Static_assert(offsetof(SharedRef412, obj) == 4 && offsetof(SharedRef412, next) == 8 && offsetof(SharedRef412, prev) == 0xc, "SharedRef412");

GAME_FN(0x4123c0, THISCALL, void, SharedRef_Release_4123c0, (SharedRef412 *self)) {
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                CALL_THIS(((uint32_t *)*self->obj)[7], self->obj, 1);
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
