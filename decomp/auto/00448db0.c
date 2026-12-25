#include "../types/std.h"

/* shared-ref release: the last holder runs the object's deleting destructor */
GAME_FN(0x448db0, THISCALL, void, SharedRef_Unlink, (SharedRef *self)) {
    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != NULL) {
                CALL_THIS(((uint32_t *)*(uint32_t *)self->obj)[0x24 / 4], self->obj, 1);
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
