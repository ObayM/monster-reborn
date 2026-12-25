#include "../decomp.h"

/* sets the vtable pointer of an object */
GAME_FN(0x40c2c0, THISCALL, void, SharedRef_DestructBase, (void *self)) {
    *(uint32_t *)self = ADDR(SharedRef_BaseVtable);
}
