#include "../types/std.h"

/* SharedRef destructor: releases the shared reference and resets the vtable */
GAME_FN(0x48ed30, THISCALL, void, SharedRef_DestructModule, (SharedRef *self)) {
    self->vtbl = ADDR(ModuleRef_Vtable);

    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != NULL)
                VCALL(self->obj, 0, 1);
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
