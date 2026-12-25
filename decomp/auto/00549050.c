#include "../types/frame_hook.h"

/* installs the vtable at offset 0 of the object */
GAME_FN(0x549050, THISCALL, void, Hook_Destruct, (Hook *self)) {
    self->vtbl = ADDR(Hook_Vtable);
}
