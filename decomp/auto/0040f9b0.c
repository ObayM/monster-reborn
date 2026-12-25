#include "../types/deck_store.h"

/* destructor: frees the buffer's data and clears the fields */
GAME_FN(0x40f9b0, THISCALL, void, Buffer_Destruct, (Buffer *self)) {
    self->vtbl = ADDR(Buffer_Vtable);
    CALL(Mem_Free, self->data);
    self->data = NULL;
    self->length = 0;
    self->room = 0;
}
