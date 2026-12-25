#include "../types/std.h"

/* A shared reference to an object: linked to itself as its only owner when asked, otherwise empty. */
GAME_FN(0x54da70, THISCALL, SharedRef *, SurfaceFactoryRef_Construct, (SharedRef *self, uint32_t object, uint32_t linked)) {
    self->obj = (void *)object;
    self->vtbl = ADDR(SurfaceFactoryRef_Vtable);
    if ((uint8_t)linked != 0) {
        self->prev = self;
        self->next = self;
    } else {
        self->prev = NULL;
        self->next = NULL;
    }
    return self;
}
