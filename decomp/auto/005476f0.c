#include "../types/transition.h"

/* next value on the way from `from` to `to` */
GAME_FN(0x5476f0, THISCALL, int32_t, Tween_Next, (Tween *self)) {
    int32_t total = self->steps;
    int32_t n = self->step;
    if (n >= total) return self->value = self->to;
    self->step = ++n;
    return self->value = (int32_t)((uint32_t)(self->to - self->from) * n) / total + self->from;
}
