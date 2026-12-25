#include "../types/std.h"

/* constructor for a circular-list node object: stores a value, sets vtable, links to itself if flag is set */
GAME_FN(0x41cc60, THISCALL, void *, SharedRef_InitTextLayout, (SharedRef *self, uint32_t obj, uint32_t flag)) {
    self->obj = (void *)obj;
    self->vtbl = ADDR(SharedRef_TextLayoutVtable);
    if ((uint8_t)flag != 0) {
        self->prev = self;
        self->next = self;
    } else {
        self->prev = NULL;
        self->next = NULL;
    }
    return self;
}
