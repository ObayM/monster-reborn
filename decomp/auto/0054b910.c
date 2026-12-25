#include "../types/movie.h"

/* destructor: switches to the class vtable, releases the owned player, then restores the base vtable */
GAME_FN(0x54b910, THISCALL, void, MovieRef_Destruct, (MovieRef *self)) {
    self->vtbl = ADDR(MovieRef_Vtable);
    if (self->owns && self->player) {
        VCALL(self->player, 0x00, 1);
    }
    self->vtbl = ADDR(MovieBase_Vtable);
}
