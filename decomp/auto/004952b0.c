#include "../decomp.h"

/* returns the 32-bit field at offset 0x10 of this object */
GAME_FN(0x4952b0, THISCALL, uint32_t, DistortMap_GetData, (uint32_t self)) {
    return *(uint32_t *)(self + 0x10);
}
