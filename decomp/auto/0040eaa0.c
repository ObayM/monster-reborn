#include "../types/std.h"

/* shared pointer on a ring: the last one to let go deletes the object */
GAME_FN(0x40eaa0, THISCALL, void, SharedRef_ResetImage, (SharedRef *self)) {
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                VCALL(self->obj, 4, 1);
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
