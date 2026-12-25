#include "../types/std.h"

/* SharedRef destructor: leaves the share ring, destroying the object if it was the last holder */
GAME_FN(0x412340, THISCALL, void, SharedRef_DestructScene, (SharedRef *self)) {
    self->vtbl = ADDR(SceneRef_Vtable);
    if (self->next) {
        if (self->next == self) {
            if (self->obj)
                VCALL(self->obj, 0x1c, 1);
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
