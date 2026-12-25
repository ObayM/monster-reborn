#include "../types/field_view.h"

/* advances a cursor: steps the terrain fade time while the drawn terrain still differs from the next one, always counts a frame */
GAME_FN(0x449830, THISCALL, uint32_t, FieldView_Update, (FieldView *self)) {
    uint32_t terrain = self->terrain;
    if (terrain != self->next_terrain) {
        self->time += 8;
    }
    self->counter += 1;
    return terrain;
}
