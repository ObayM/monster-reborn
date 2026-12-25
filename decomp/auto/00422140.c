#include "../types/std.h"

/* initializes a shared-reference wrapper with an optional intrusive circular-list link */
GAME_FN(0x422140, THISCALL, SharedRef *, SharedRef_InitLanGame, (SharedRef *self, uint32_t obj, uint32_t linked)) {
    self->obj = (void *)(uintptr_t)obj;
    self->vtbl = ADDR(LanGameRef_Vtable);
    if ((uint8_t)linked != 0) {
        self->prev = self;
        self->next = self;
    } else {
        self->prev = NULL;
        self->next = NULL;
    }
    return self;
}
