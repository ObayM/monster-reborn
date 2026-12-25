#include "../types/scene_stack.h"

/* Forwards to the current scene through vtable slot 0x14, false when the stack is empty. */
GAME_FN(0x55cd00, THISCALL, uint8_t, SceneStack_AskScene, (SceneStack *self)) {
    void *scene = self->current.scene.obj;
    if (!scene) {
        return 0;
    }
    return (uint8_t)VCALL(scene, 0x14);
}
