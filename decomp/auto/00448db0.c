#include "../decomp.h"

/* shared-ref release: last holder calls the object's vtable[0x24/4] deleting destructor */
typedef struct SharedRef448db0 SharedRef448db0;
struct SharedRef448db0 {
    void **vtbl;                /* 0x00 */
    void ***obj;                /* 0x04 */
    SharedRef448db0 *next;      /* 0x08 */
    SharedRef448db0 *prev;      /* 0x0c */
};
_Static_assert(offsetof(SharedRef448db0, obj) == 4 && offsetof(SharedRef448db0, next) == 8 && offsetof(SharedRef448db0, prev) == 0xc, "SharedRef448db0");

GAME_FN(0x448db0, THISCALL, void, SharedRef_Release_448db0, (SharedRef448db0 *self)) {
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                CALL_THIS(((uint32_t *)*self->obj)[0x24 / 4], self->obj, 1);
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
