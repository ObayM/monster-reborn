#include "../decomp.h"

/* returns the 32-bit field at offset 0x24 of this object */
GAME_FN(0x55e0a0, THISCALL, uint32_t, Sound_GetDuration, (uint32_t self)) {
    return *(uint32_t *)(self + 0x24);
}
