/* Value moving between two ends */
#include "../types/transition.h"

/* zeroes all five fields of the tween */
GAME_FN(0x5476a0, THISCALL, void, Tween_Clear, (Tween *self)) {
    self->from = 0;
    self->to = 0;
    self->value = 0;
    self->steps = 0;
    self->step = 0;
}

/* starts moving value from `value` to `to` over `steps` steps */
GAME_FN(0x5476c0, THISCALL, void, Tween_Start, (Tween *self, int32_t value, int32_t to, int32_t steps)) {
    self->from = value;
    self->value = value;
    self->to = to;
    self->steps = steps;
    self->step = 0;
}

/* next value on the way from `from` to `to` */
GAME_FN(0x5476f0, THISCALL, int32_t, Tween_Next, (Tween *self)) {
    int32_t total = self->steps;
    int32_t n = self->step;
    if (n >= total) return self->value = self->to;
    self->step = ++n;
    return self->value = (int32_t)((uint32_t)(self->to - self->from) * n) / total + self->from;
}

GAME_EMPTY_INIT(0x547720, Tween_StaticInit1)
GAME_EMPTY_INIT(0x547750, Tween_StaticInit2)
