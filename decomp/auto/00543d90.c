#include "../types/std.h"

/* constructor: stores the owner, sets the StringList vtable and links the ref into its own ring when flag is set */
GAME_FN(0x543d90, THISCALL, SharedRef *, SharedRef_InitStringList, (SharedRef *self, uint32_t obj, uint32_t flag)) {
    self->obj = (void *)(uintptr_t)obj;
    self->vtbl = ADDR(StringListRef_Vtable);
    if ((uint8_t)flag != 0) {
        self->prev = self;
        self->next = self;
    } else {
        self->prev = NULL;
        self->next = NULL;
    }
    return self;
}
