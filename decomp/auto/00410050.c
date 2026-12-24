#include "../decomp.h"

/* sets the object's vtable pointer */
GAME_FN(0x410050, THISCALL, void, Object_SetVtbl_410050, (void *self)) {
    *(uint32_t *)self = 0x5da57c;
}
