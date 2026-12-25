#include "../types/std.h"

/* destructor of a shared reference node: unlinks it from the ring and, when it was the only
 * user left, lets the shared object delete itself */
GAME_FN(0x448fd0, THISCALL, void, SharedRef_DestructPanel, (SharedRef *self)) {
    self->vtbl = ADDR(PanelRef_Vtable);

    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != NULL) {
                uint32_t vtable = *(uint32_t *)self->obj;
                CALL_THIS(*(uint32_t *)vtable, self->obj, 1);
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
