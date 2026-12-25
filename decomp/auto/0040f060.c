#include "../types/image_list.h"

/* clears an OwnedPtr's ownership flag and pointer, returning the old pointer */
GAME_FN(0x40f060, THISCALL, uint32_t, OwnedPtr_Detach, (OwnedPtr *self)) {
    uint32_t old_ptr = (uint32_t)self->ptr;
    self->owns = 0;
    self->ptr = NULL;
    return old_ptr;
}
