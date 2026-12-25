#include "../decomp.h"

/* returns the 32-bit field at offset 0x64 of this object */
GAME_FN(0x41ac50, THISCALL, uint32_t, Surface_GetKeyPixel, (uint32_t self)) {
    return *(uint32_t *)(self + 0x64);
}
