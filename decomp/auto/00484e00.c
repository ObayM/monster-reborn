#include "../types/screen.h"

/* destructor: lets go of the movie and restores the base vtable */
GAME_FN(0x484e00, THISCALL, void, MovieScreen_Destruct, (MovieScreen *self)) {
    CALL(MovieRef_Destruct, &self->movie);
    self->screen.vtbl = ADDR(Screen_BaseVtable);
}
