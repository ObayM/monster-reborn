#include "../types/attack_display.h"

/* starts the attack flight: clamps the timer and remembers who is attacked */
GAME_FN(0x413b30, CDECLCALL, void, AttackDisplay_SetTarget, (int32_t player, uint32_t place)) {
    AttackDisplay *self = AttackDisplay_Instance;
    int32_t timer = self->timer;
    self->state = ATTACK_FLYING;
    if (timer > 0x80) {
        timer = 0x80;
    }
    self->timer = timer;
    self->target_player = player < 0 ? 1 - self->player : player;
    self->target_place = place;
}
