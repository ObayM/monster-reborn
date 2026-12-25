#include "../types/attack_display.h"

/* Hides the sword. */
GAME_FN(0x413ac0, CDECLCALL, uint32_t, AttackDisplay_Hide, (void)) {
    AttackDisplay *self = AttackDisplay_Instance;
    self->state = ATTACK_HIDDEN;
    return (uint32_t)self;
}
