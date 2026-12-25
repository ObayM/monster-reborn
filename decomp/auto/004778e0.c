#include "../types/std.h"

/* shared-ref destructor: unlinks from the ring, releases the object if it was the only reference */
GAME_FN(0x4778e0, THISCALL, void, SharedRef_DestructNumber, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = (uint32_t)ADDR(NumberRef_Vtable);
    if (next != NULL) {
        if (self == next) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            self->vtbl = (uint32_t)ADDR(BaseRef_Vtable);
            return;
        }
        next->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = (uint32_t)ADDR(BaseRef_Vtable);
}
