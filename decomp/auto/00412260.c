#include "../types/std.h"

/* SharedRef destructor: leaves the share ring, deleting the object if it was the last holder */
GAME_FN(0x412260, THISCALL, void, SharedRef_DestructLayer, (SharedRef *self)) {
    self->vtbl = ADDR(LayerRef_Vtable);
    if (self->next) {
        if (self->next == self) {
            if (self->obj)
                VCALL(self->obj, 0x00, 1);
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
