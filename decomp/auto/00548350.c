#include "../decomp.h"

/* returns the 32-bit field at offset 0x214 of this object */
GAME_FN(0x548350, THISCALL, uint32_t, sub_548350, (uint32_t self)) {
    return *(uint32_t *)(self + 0x214);
}
