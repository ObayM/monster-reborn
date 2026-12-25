#include "../types/transition.h"

/* starts moving value from `value` to `to` over `steps` steps */
GAME_FN(0x5476c0, THISCALL, void, Tween_Start, (Tween *self, int32_t value, int32_t to, int32_t steps)) {
    self->from = value;
    self->value = value;
    self->to = to;
    self->steps = steps;
    self->step = 0;
}
