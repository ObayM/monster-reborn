#include "../decomp.h"

/* sets the object's vtable pointer */
GAME_FN(0x491c70, THISCALL, void, SetVTable_491c70, (void *self)) {
    *(uint32_t *)self = 0x5dbf58;
}
