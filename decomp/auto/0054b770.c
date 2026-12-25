#include "../types/movie.h"

/* constructor: clears owns and player, then sets the vtable and creates the player */
GAME_FN(0x54b770, THISCALL, void *, MovieRef_Construct, (MovieRef *self)) {
    self->owns = 0;
    self->player = NULL;
    self->vtbl = ADDR(MovieRef_Vtable);
    CALL(MovieRef_CreatePlayer, self);
    return self;
}
