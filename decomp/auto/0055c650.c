#include "../types/scene_stack.h"

GAME_FN(0x55c650, THISCALL, uint32_t, SceneStack_GetScene, (SceneStack *self)) {
    return (uint32_t)self->current.scene.obj;
}
