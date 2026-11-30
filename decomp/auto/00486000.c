#include "../decomp.h"

/* constructor: installs vtable, clears the following fields */
GAME_FN(0x486000, THISCALL, void, sub_486000, (uint32_t *self)) {
    self[0] = 0x5dbd20;
    self[1] = 0;
    *(uint8_t *)((uint8_t *)self + 8) = 0;
}
