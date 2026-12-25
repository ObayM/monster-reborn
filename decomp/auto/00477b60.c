#include "../types/std.h"

/* constructor for a ring node carrying a key: sets the vtable and self-links or clears the links */
GAME_FN(0x477b60, THISCALL, SharedRef *, SharedRef_ConstructString, (SharedRef *self, uint32_t value, uint8_t linked)) {
    self->obj = (void *)value;
    self->vtbl = ADDR(StringRef_Vtable);
    if (linked != 0) {
        self->prev = self;
        self->next = self;
    } else {
        self->prev = NULL;
        self->next = NULL;
    }
    return self;
}
