#include "../decomp.h"

/* returns the 32-bit field at offset 0x2c of this object */
GAME_FN(0x55c640, THISCALL, uint32_t, SceneStack_GetSceneId, (uint32_t self)) {
    return *(uint32_t *)(self + 0x2c);
}
