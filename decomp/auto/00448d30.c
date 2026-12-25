#include "../types/std.h"

/* releases a shared reference and resets the object to its base vtable */
GAME_FN(0x448d30, THISCALL, void, SharedRef_DestructInput, (SharedRef *self)) {
    self->vtbl = ADDR(InputRef_Vtable);
    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != NULL) {
                CALL_THIS(((uint32_t *)*(uint32_t *)self->obj)[0x24 / 4], self->obj, 1);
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
