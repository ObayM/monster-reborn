#include "../types/std.h"

/* lets go of the shared object: the last reference deletes it through vtable slot 3 */
GAME_FN(0x4126b0, THISCALL, void, SharedRef_ReleaseGameScreen, (SharedRef *self)) {
    SharedRef *next = self->next;
    if (next != NULL) {
        if (next == self) {
            if (self->obj != NULL) {
                uint32_t *vtbl = *(uint32_t **)self->obj;
                CALL_THIS(vtbl[3], self->obj, 1);
                self->prev = NULL;
                self->next = NULL;
                self->obj = NULL;
                return;
            }
        } else {
            next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
}
