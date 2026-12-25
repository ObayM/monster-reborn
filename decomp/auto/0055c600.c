#include "../types/scene_stack.h"

/* Asks to open a screen and keep this one alive underneath. */
GAME_FN(0x55c600, THISCALL, uint32_t, SceneStack_Call, (SceneStack *self, uint32_t value)) {
    self->command = SCENES_CALL;
    self->argument = value;
    return value;
}
