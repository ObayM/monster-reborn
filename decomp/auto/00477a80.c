#include "../types/std.h"

/* destructor for a shared-reference object on a circular list; sets vtable, unlinks, frees obj if last */
GAME_FN(0x477a80, THISCALL, void, SharedRef_DestructArray, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(ArrayRef_Vtable);
    if (next) {
        if (next == self) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            self->vtbl = ADDR(BaseRef_Vtable);
            return;
        }
        next->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}
