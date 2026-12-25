#include "../types/match.h"

GAME_FN(0x446de0, THISCALL, uint32_t, Prize_ResetTimers, (Prize *self)) {
    self->time = 0;
    self->leave_time = 0;
    return 0;
}
