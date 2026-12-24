#include "../decomp.h"

/* constructor: installs the vtable and clears a global flag */
GAME_FN(0x44ccc0, THISCALL, void, sub_44ccc0, (void *self)) {
    *(uint32_t *)self = 0x5db234;
    GAME_VAR(uint32_t, 0x5f3400) = 0;
}
