#include "../types/std.h"

/* constructor for a circular-list node: stores vtable and owner, links to itself when flag is set, else clears links */
GAME_FN(0x4779d0, THISCALL, uint32_t, SharedRef_ConstructTile, (SharedRef *self, uint32_t owner, uint32_t link_self)) {
    self->obj = (void *)owner;
    self->vtbl = ADDR(TileRef_Vtable);
    if ((uint8_t)link_self != 0) {
        self->prev = self;
        self->next = self;
        return (uint32_t)self;
    }
    self->prev = NULL;
    self->next = NULL;
    return (uint32_t)self;
}
