#include "../decomp.h"

/* returns the 32-bit field at offset 0x70 of this object */
GAME_FN(0x4ac1f0, THISCALL, uint32_t, sub_4ac1f0, (uint32_t self)) {
    return *(uint32_t *)(self + 0x70);
}
