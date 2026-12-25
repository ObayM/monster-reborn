#include "../types/deck_store.h"

/* constructor: zeroes the buffer fields, sets the vtable, then opens it for writing */
GAME_FN(0x40f950, THISCALL, uint32_t *, Buffer_Construct, (Buffer *self)) {
    volatile uint8_t zero = 0;
    self->flag = zero;
    self->data = NULL;
    self->length = 0;
    self->room = 0;
    self->vtbl = ADDR(Buffer_Vtable);
    CALL(ByteBuffer_BeginWrite, self);
    return (uint32_t *)self;
}
