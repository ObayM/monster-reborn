#include "../decomp.h"

/* sets the vtable pointer of an object */
GAME_FN(0x40c2c0, THISCALL, void, SetVTable_40c2c0, (void *self)) {
    *(uint32_t *)self = 0x5da448;
}
