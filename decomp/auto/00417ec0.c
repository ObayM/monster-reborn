#include "../types/std.h"

/* initializes a node, calling a virtual reset and allocating a 0x80-byte object for it; returns the object */
GAME_FN(0x417ec0, THISCALL, uint32_t, SharedRef_NewSurface, (SharedRef *self)) {
    CALL_THIS(((uint32_t *)self->vtbl)[1], self);

    uint32_t surface = CALL(Mem_Alloc, 0x80);
    if (surface != 0) {
        surface = CALL(Surface_Construct, surface);
    }

    self->obj = (void *)surface;
    self->prev = self;
    self->next = self;
    return surface;
}
