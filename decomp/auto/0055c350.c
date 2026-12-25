#include "../types/transition.h"

/* sets the range the value moves in and how far it goes per frame */
GAME_FN(0x55c350, THISCALL, void, Slide_SetRange, (Slide *self, uint32_t from, uint32_t to, uint32_t step)) {
    self->step = step;
    self->from = from;
    self->to = to;
}
