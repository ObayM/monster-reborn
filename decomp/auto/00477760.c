#include "../types/std.h"

/* initializes a shared badge reference; self-links it when the flag is non-zero */
GAME_FN(0x477760, THISCALL, void, SharedRef_ConstructBadge, (SharedRef *self, uint32_t value, uint8_t selfLink)) {
    self->obj = (void *)value;
    self->vtbl = ADDR(BadgeRef_Vtable);
    if (selfLink != 0) {
        self->next = self;
        self->prev = self;
    } else {
        self->next = NULL;
        self->prev = NULL;
    }
}
