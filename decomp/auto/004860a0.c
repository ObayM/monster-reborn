#include "../types/std.h"

/* releases the shared-object link and resets the ref's vtable to the base class */
GAME_FN(0x4860a0, THISCALL, void, SharedRef_DestructFileWindow, (SharedRef *self)) {
    self->vtbl = ADDR(FileWindowRef_Vtable);

    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != NULL) {
                VCALL(self->obj, 0, 1);
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }

    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}
