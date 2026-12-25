#include "../types/std.h"

/* SharedRef destructor: unlinks the shared object from the circular list and falls back to the base vtable */
GAME_FN(0x40c330, THISCALL, void, SharedRef_DestructCardView, (SharedRef *self)) {
    self->vtbl = ADDR(CardViewRef_Vtable);
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                CALL_THIS((*(uint32_t **)self->obj)[0], self->obj, 1);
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
