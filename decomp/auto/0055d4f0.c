#include "../types/transition.h"

/* sets two flags and a field, then forwards the remaining args to two helpers on the sub-object at +0x48 */
GAME_FN(0x55d4f0, THISCALL, uint32_t, Transition_Start, (Transition *self, uint32_t kind, uint32_t step, uint32_t from, uint32_t to)) {
    self->active = 1;
    self->unknown_45 = 1;
    self->kind = kind;
    CALL(Slide_SetRange, &self->progress, from, to, step);
    return CALL(Slide_Reset, &self->progress);
}
