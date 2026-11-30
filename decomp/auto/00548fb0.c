#include "../decomp.h"

/* sets the object's vtable pointer at offset 0 */
GAME_FN(0x548fb0, THISCALL, void, InitVtable_548fb0, (void *self)) {
    *(uint32_t *)self = 0x5dc990;
}
