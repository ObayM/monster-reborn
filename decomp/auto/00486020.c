#include "../types/std.h"

/* constructs a shared reference to an input: stores the object and links the ring to itself when it owns it */
GAME_FN(0x486020, THISCALL, SharedRef *, SharedRef_ConstructInput, (SharedRef *self, uint32_t object, uint32_t owns)) {
    self->obj = (void *)object;
    self->vtbl = ADDR(InputRef_Vtable);
    if ((uint8_t)owns != 0) {
        self->prev = self;
        self->next = self;
    } else {
        self->prev = NULL;
        self->next = NULL;
    }
    return self;
}
