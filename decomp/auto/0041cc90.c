#include "../types/std.h"

/* shared-ref destructor: sets vtable, releases from circular share list (deleting object if last), resets vtable to base */
GAME_FN(0x41cc90, THISCALL, void, SharedRef_DestructTextLayout, (SharedRef *self)) {
    self->vtbl = ADDR(SharedRef_TextLayoutVtable);
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                uint32_t *vtbl = *(uint32_t **)self->obj;
                CALL_THIS(vtbl[0], self->obj, 1);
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
