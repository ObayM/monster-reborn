#include "../types/deck_store.h"

/* constructor: base init, clears fields, sets vtable, stores this in global singleton pointer */
GAME_FN(0x410060, THISCALL, uint32_t, SaveFile_Construct, (SaveFile *self)) {
    CALL(GameFile_Construct, self);
    self->needs_reset = 0;
    self->unknown_31[0] = 0;
    /* the empty allocator byte, whatever the caller's stack held there */
    self->path.alloc = (uint8_t)((uint32_t)self >> 24);
    String_Reset(&self->path);
    *(uint32_t *)self = ADDR(SaveFile_Vtable);
    SaveFile_Instance = self;
    return (uint32_t)self;
}
