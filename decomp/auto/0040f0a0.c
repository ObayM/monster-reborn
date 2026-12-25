#include "../types/image_list.h"

/* scalar-deleting destructor: releases the owned object if there is one, optionally frees self */
GAME_FN(0x40f0a0, THISCALL, void *, OwnedPtr_Delete, (OwnedPtr *self, uint32_t flags)) {
    if (self->owns != 0 && self->ptr != NULL) {
        CALL_THIS(*(uint32_t *)*(uint32_t *)self->ptr, self->ptr, 1);
    }
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
