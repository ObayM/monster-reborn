#include "../types/std.h"

/* Lets go of a scene reference: leaves the share ring, destroying the object if it was the last holder */
GAME_FN(0x4123c0, THISCALL, void, SharedRef_ReleaseScene, (SharedRef *self)) {
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                VCALL(self->obj, 0x1c, 1);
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
