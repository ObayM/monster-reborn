#include "../types/std.h"

/* releases a message box reference: deletes or unlinks the shared object, then resets the wrapper */
GAME_FN(0x486150, THISCALL, void, SharedRef_DestructMessageBox, (SharedRef *self)) {
    self->vtbl = ADDR(MessageBoxRef_Vtable);
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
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
