#include "../types/deck_table.h"

/* starts an empty search string; the allocator byte is the empty allocator's leftover, here the high byte of self */
GAME_FN(0x463d30, THISCALL, TypeAhead *, TypeAhead_Construct, (TypeAhead *self))
{
    self->typed.alloc = (uint8_t)((uint32_t)self >> 24);
    self->typed.text = NULL;
    self->typed.length = 0;
    self->typed.room = 0;
    return self;
}
