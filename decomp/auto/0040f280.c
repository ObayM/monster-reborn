#include "../decomp.h"

/* installs the vtable for this object */
GAME_FN(0x40f280, THISCALL, void, Rand_DestructBase, (void *self)) {
    *(uint32_t *)self = ADDR(Rand_BaseVtable);
}
