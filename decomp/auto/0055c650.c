#include "../decomp.h"

/* returns the 32-bit field at offset 0x20 of this object */
GAME_FN(0x55c650, THISCALL, uint32_t, SceneStack_GetScene, (uint32_t self)) {
    return *(uint32_t *)(self + 0x20);
}
