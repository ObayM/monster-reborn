#include "../types/bust_up.h"

/* allocates a BustUpStart, constructs it and sets its vtable; returns NULL if allocation fails */
GAME_FN(0x415130, CDECLCALL, uint32_t *, BustUpStart_New, (void)) {
    BustUpStart *self = (BustUpStart *)CALL(Mem_Alloc, sizeof(BustUpStart));
    if (!self) {
        return NULL;
    }
    CALL(BustUpStart_Construct, self);
    self->vtbl = ADDR(BustUpStart_Vtable);
    return (uint32_t *)self;
}
