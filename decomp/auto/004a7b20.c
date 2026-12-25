#include "../types/std.h"

/* lets go of the shared object this node holds and leaves the ring of references */
GAME_FN(0x4a7b20, THISCALL, void, SharedRef_DestructRect, (SharedRef *self)) {
    self->vtbl = ADDR(RectRef_Vtable);
    if (self->next) {
        if (self->next == self) {
            CALL(Mem_Free, self->obj);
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
