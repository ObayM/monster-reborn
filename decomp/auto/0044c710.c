#include "../types/std.h"

GAME_FN(0x44c710, THISCALL, void *, Vector_Construct, (Vector *self)) {
    /* the allocator byte of a vector is the high byte of its own address */
    ORIG_STACK(uint32_t, 0) = (uint32_t)self;
    self->alloc = ORIG_STACK(uint8_t, 3);
    self->first = NULL;
    self->last = NULL;
    self->end = NULL;
    return self;
}
