#include "../decomp.h"

/* sets the object's vtable pointer */
GAME_FN(0x44cf40, THISCALL, void, SetVtable_44cf40, (void *self)) {
    *(uint32_t *)self = 0x5db258;
}
