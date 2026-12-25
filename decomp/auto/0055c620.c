#include "../types/scene_stack.h"

GAME_FN(0x55c620, THISCALL, void, SceneStack_Return, (SceneStack *self)) {
    self->command = SCENES_RETURN;
}
