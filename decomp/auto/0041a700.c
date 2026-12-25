#include "../types/std.h"

/* constructor for a circular shared-reference node: sets the vtable, stores the object, links to itself if flag is set */
GAME_FN(0x41a700, THISCALL, SharedRef *, SharedRef_InitCardPicture, (SharedRef *self, uint32_t owner, uint32_t flag)) {
    self->obj = (void *)owner;
    self->vtbl = ADDR(CardPictureRef_Vtable);
    if ((uint8_t)flag != 0) {
        self->prev = self;
        self->next = self;
        return self;
    }
    self->prev = NULL;
    self->next = NULL;
    return self;
}
