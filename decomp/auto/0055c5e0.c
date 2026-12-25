#include "../types/scene_stack.h"

/* Asks to open a screen and recreate this one on return. */
GAME_FN(0x55c5e0, THISCALL, uint32_t, SceneStack_CallUnloading, (SceneStack *self, uint32_t value)) {
    self->command = SCENES_CALL_UNLOADING;
    self->argument = value;
    return value;
}
