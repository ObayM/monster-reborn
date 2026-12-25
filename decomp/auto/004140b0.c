#include "../types/attack_display.h"

/* stores the damage and result flags of both players, then pauses or shows the result */
GAME_FN(0x4140b0, THISCALL, void, AttackDisplay_SetResult, (AttackDisplay *self, uint32_t p0_damage, uint32_t p1_damage, uint32_t p0_flags, uint32_t p1_flags)) {
    self->damage[0] = p0_damage;
    self->flags[0] = p0_flags;
    int32_t target_place = self->target_place;
    self->damage[1] = p1_damage;
    self->flags[1] = p1_flags;
    self->timer = 0;
    if (target_place != -1) {
        int32_t defender = (self->player == 0) ? 1 : 0;
        if ((self->flags[defender] & 2) == 0 && self->damage[defender] == 0) {
            self->state = ATTACK_PAUSE;
            return;
        }
    }
    self->state = ATTACK_RESULT;
}
