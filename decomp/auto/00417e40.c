#include "../types/std.h"

/* lets a shared bust-up picture reference go: leaves its ring of users, or destroys the picture when it was the last one */
GAME_FN(0x417e40, THISCALL, void, SharedRef_DestructBustUpPicture, (SharedRef *self)) {
    self->vtbl = ADDR(BustUpPictureRef_Vtable);

    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != NULL) {
                uint32_t *obj = (uint32_t *)self->obj;
                CALL_THIS(*(uint32_t *)*obj, obj, 1);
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
