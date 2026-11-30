#include "../decomp.h"

/* installs the vtable for this object */
GAME_FN(0x40f280, THISCALL, void, Object_SetVtbl_40f280, (void *self)) {
    *(uint32_t *)self = 0x5da568;
}
