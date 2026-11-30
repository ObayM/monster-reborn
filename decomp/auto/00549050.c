#include "../decomp.h"

/* installs the vtable at offset 0 of the object */
GAME_FN(0x549050, THISCALL, void, Obj_InitVtable_549050, (uint32_t *self)) {
    self[0] = 0x5dc9a4;
}
