#include "../types/std.h"

/* SharedRef destructor: the last owner deletes the shared object, others just leave the ring */
GAME_FN(0x477ae0, THISCALL, void, SharedRef_DestructSideBalance, (SharedRef *self)) {
    self->vtbl = ADDR(SideBalanceRef_Vtable);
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
