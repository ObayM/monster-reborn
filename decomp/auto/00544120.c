#include "../types/std.h"

/* releases current reference and takes ownership of a new object if non-null */
GAME_FN(0x544120, THISCALL, void, SharedRef_Set, (SharedRef *self, void *obj)) {
    CALL_THIS(FIELD(uint32_t, self->vtbl, 4), self);
    if (obj) {
        self->obj = obj;
        self->prev = self;
        self->next = self;
    }
}
