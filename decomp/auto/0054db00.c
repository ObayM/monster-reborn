#include "../types/std.h"

/* shared-pointer style release: the last owner on the ring frees the object */
GAME_FN(0x54db00, THISCALL, void, SurfaceFactoryRef_Release, (SharedRef *self)) {
    if (!self->next) {
        self->obj = NULL;
        return;
    }
    if (self->next == self) {
        CALL(Mem_Free, self->obj);
        self->prev = NULL;
        self->next = NULL;
        self->obj = NULL;
        return;
    }
    self->next->prev = self->prev;
    self->prev->next = self->next;
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
}
