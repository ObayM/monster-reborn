#include "../types/dib.h"

/* constructor: sets the vtable pointer and clears the bits, bitmap and memory DC */
GAME_FN(0x4a4bd0, THISCALL, void, Dib_Construct, (Dib *self)) {
    self->vtbl = ADDR(Dib_Vtable);
    self->bits = NULL;
    self->dc = 0;
    self->bitmap = 0;
}
