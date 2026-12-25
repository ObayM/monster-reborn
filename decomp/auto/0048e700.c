#include "../types/audio_reader.h"

/* constructor: an empty path string, Module_Load fills it in */
GAME_FN(0x48e700, THISCALL, uint8_t *, Module_Construct, (Module *self, uint32_t path))
{
    self->path.alloc = path;
    String_Reset(&self->path);
    self->vtbl = ADDR(Module_Vtable);
    CALL(Module_Load, self, path);
    return (uint8_t *)self;
}
