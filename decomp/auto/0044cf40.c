#include "../types/screen.h"

/* Destructor: only sets the base vtable */
GAME_FN(0x44cf40, THISCALL, void, Screen_DestructBase, (Screen *self)) {
    self->vtbl = ADDR(Screen_BaseVtable);
}
