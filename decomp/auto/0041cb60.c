#include "../types/std.h"

/* Tears down a shared-reference object: unlinks it from its sharing ring, deleting the
 * object when it was the last one, then points the vtable back at the base destructor */
GAME_FN(0x41cb60, THISCALL, void, SharedRef_DestructMouse, (SharedRef *self)) {
    self->vtbl = ADDR(MouseRef_Vtable);
    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != NULL) {
                uint32_t obj_vtbl = *(uint32_t *)self->obj;
                CALL_THIS(*(uint32_t *)(obj_vtbl + 0x24), self->obj, 1);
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
