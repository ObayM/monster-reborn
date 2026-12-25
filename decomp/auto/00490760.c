#include "../types/music.h"

/* destructor: runs the real destructor, restores the base vtable, frees when asked */
GAME_FN(0x490760, THISCALL, uint32_t, Music_Delete, (Music *self, uint32_t flags)) {
    CALL(Music_Destruct, self);
    self->base_vtbl = ADDR(Music_BaseVtable);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
