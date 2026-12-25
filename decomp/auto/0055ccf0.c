#include "../types/scene_stack.h"

/* True while no scene is on the stack. */
GAME_FN(0x55ccf0, THISCALL, int32_t, SceneStack_IsEmpty, (SceneStack *self)) {
    return self->current.scene.obj == NULL;
}
