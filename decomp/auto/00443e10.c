#include "../decomp.h"

/* sets the object's vtable pointer */
GAME_FN(0x443e10, THISCALL, void, Object_SetVtable_443e10, (uint32_t *self)) {
    *self = STR(0x5daf3c, " >D");
}
