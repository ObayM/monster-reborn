#include "../types/std.h"

/* shared-reference destructor: unlinks the reference, deleting the object when it was the only one left */
GAME_FN(0x47c240, THISCALL, void, SharedRef_DestructTextFactory, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(TextFactoryRef_Vtable);
    if (next != NULL) {
        if (next == self) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = 0;
            self->vtbl = ADDR(BaseRef_Vtable);
            return;
        }
        next->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = 0;
    self->vtbl = ADDR(BaseRef_Vtable);
}
