#include "../types/scene_stack.h"

GAME_FN(0x55c640, THISCALL, uint32_t, SceneStack_GetSceneId, (SceneStack *self)) {
    return (uint32_t)self->current.id;
}
