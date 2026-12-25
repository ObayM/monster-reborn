#include "../types/scene_stack.h"

GAME_FN(0x55c630, THISCALL, void, SceneStack_Quit, (SceneStack *self)) {
    self->command = SCENES_QUIT;
}
