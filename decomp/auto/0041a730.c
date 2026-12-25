#include "../types/std.h"

/* destructor for a card picture reference: unlinks itself, releases the shared object, switches to the base vtable */
GAME_FN(0x41a730, THISCALL, void, SharedRef_DestructCardPicture, (SharedRef *self)) {
    self->vtbl = ADDR(CardPictureRef_Vtable);
    if (self->next) {
        if (self->next == self) {
            if (self->obj) {
                VCALL(self->obj, 0, 1);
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
