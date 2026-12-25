#include "../types/attack_display.h"

/* true while the sword is flying, paused or showing the result */
GAME_FN(0x413f10, THISCALL, uint32_t, AttackDisplay_IsBusy, (AttackDisplay *self)) {
    return self->state == ATTACK_FLYING || self->state == ATTACK_PAUSE || self->state == ATTACK_RESULT;
}
