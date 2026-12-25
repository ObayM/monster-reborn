#include "../types/transition.h"

/* zeroes all five fields of the tween */
GAME_FN(0x5476a0, THISCALL, void, Tween_Clear, (Tween *self)) {
    self->from = 0;
    self->to = 0;
    self->value = 0;
    self->steps = 0;
    self->step = 0;
}
