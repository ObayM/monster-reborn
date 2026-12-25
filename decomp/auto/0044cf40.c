#include "../decomp.h"

/* sets the object's vtable pointer */
GAME_FN(0x44cf40, THISCALL, void, Screen_DestructBase, (void *self)) {
    *(uint32_t *)self = ADDR(Screen_BaseVtable);
}
