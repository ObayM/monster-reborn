#include "../decomp.h"

/* sets the object's vtable pointer at offset 0 */
GAME_FN(0x548fb0, THISCALL, void, Buttons_Destruct, (void *self)) {
    *(uint32_t *)self = ADDR(Buttons_Vtable);
}
