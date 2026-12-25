#include "../types/scene_stack.h"

/* forwards the argument to the current scene object */
GAME_FN(0x55c9b0, THISCALL, uint32_t, SceneStack_ForwardSlot4, (SceneStack *self, uint32_t argument))
{
    uint32_t *scene = (uint32_t *)(uintptr_t)self->current.scene.obj;
    if (scene) VCALL(scene, 4, argument);
    return 0;
}
