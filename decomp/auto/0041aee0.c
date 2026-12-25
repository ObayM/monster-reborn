#include "../types/card_info.h"

/* constructor: set vtable and optionally free the object */
GAME_FN(0x41aee0, THISCALL, uint32_t, TextLayoutRef_DeleteBase, (TextLayoutRef *self, uint8_t flags)) {
    self->vtbl = ADDR(TextLayoutRef_BaseVtable);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
