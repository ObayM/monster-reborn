#include "../types/std.h"

/* destructor of a shared-ownership pointer on a circular list; the last holder deletes the object */
GAME_FN(0x40c240, THISCALL, void, SharedRef_DestructEffect, (SharedRef *self)) {
    self->vtbl = ADDR(EffectRef_Vtable);
    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != NULL) {
                void **object = (void **)self->obj;
                CALL_THIS(*(uint32_t *)*object, object, 1);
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
