#include "../types/std.h"

/* lets go of a shared reference: unlinks it from the ring, deleting the object for the last user */
GAME_FN(0x41cbe0, THISCALL, void, SharedRef_DestructTextStyle, (SharedRef *self)) {
    self->vtbl = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    if (self->next) {
        if (self->next != self) {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        } else if (self->obj) {
            VCALL(self->obj, 0, 1);     /* the deleting destructor */
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}
