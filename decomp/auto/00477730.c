#include "../types/std.h"

/* constructor for a shared mouse reference: sets the vtable and the object, and links to itself when flag is nonzero */
GAME_FN(0x477730, THISCALL, void *, SharedRef_ConstructMouse, (SharedRef *self, uint32_t value, uint32_t flag)) {
    self->obj = (void *)value;
    self->vtbl = ADDR(MouseRef_Vtable);
    if ((uint8_t)flag != 0) {
        self->prev = self;
        self->next = self;
    } else {
        self->prev = NULL;
        self->next = NULL;
    }
    return self;
}
