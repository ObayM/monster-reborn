#include "../types/tutorial.h"

/* stops the transition from keeping a hole bright and clears this spotlight's flag */
GAME_FN(0x48d230, THISCALL, void, Spotlight_Hide, (Spotlight *self)) {
    uint8_t *transition = (uint8_t *)(uintptr_t)DuelTransition_Instance;
    if (transition != NULL) {
        FIELD(uint8_t, transition, 5) = 0;
    }
    self->wanted = 0;
}
