#include "../types/scene_stack.h"

/* Asks to replace the current screen. */
GAME_FN(0x55c5c0, THISCALL, uint32_t, SceneStack_GoTo, (SceneStack *self, uint32_t value)) {
    self->command = SCENES_GO_TO;
    self->argument = value;
    return value;
}
