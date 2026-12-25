#include "../types/std.h"

/* Lets go of the shared text picture reference: the last holder deletes the object, otherwise it leaves the ring. */
GAME_FN(0x45ba80, THISCALL, uint32_t, SharedRef_DestructTextPicture, (SharedRef *self)) {
    uint32_t result;

    self->vtbl = ADDR(TextPictureRef_Vtable);
    result = (uint32_t)self->next;

    if (self->next != NULL) {
        if (self->next == self) {
            void *obj = self->obj;

            if (obj != NULL) {
                result = VCALL(obj, 4, 1);
            } else {
                result = (uint32_t)self;
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
            result = (uint32_t)self->next;
        }

        self->prev = NULL;
        self->next = NULL;
    }

    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
    return result;
}
