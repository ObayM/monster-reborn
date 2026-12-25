/* A plain block of memory */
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

/* destructor: frees the buffer's data and clears the fields */
GAME_FN(0x40f9b0, THISCALL, void, Buffer_Destruct, (Buffer *self)) {
    self->vtbl = ADDR(Buffer_Vtable);
    CALL(Mem_Free, self->data);
    self->data = NULL;
    self->length = 0;
    self->room = 0;
}

GAME_DELETE(0x40f9e0, Buffer_Delete, Buffer_Destruct)
