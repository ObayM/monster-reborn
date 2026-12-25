#include "../decomp.h"

/* returns the 32-bit field at offset 0x50 of this object */
GAME_FN(0x497710, THISCALL, uint32_t, Canvas_GetKeyColor, (uint32_t self)) {
    return *(uint32_t *)(self + 0x50);
}
