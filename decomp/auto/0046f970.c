#include "../types/label.h"

/* Computes the pixel rect of one cell of the label's picture; index -1 means 10. */
GAME_FN(0x46f970, THISCALL, void, Label_GetCellRect, (Label *self, int32_t index, uint32_t *out)) {
    if (index == -1) {
        index = 10;
    }
    out[0] = self->cell_width * (uint32_t)index;
    out[2] = (uint32_t)(index + 1) * self->cell_width;
    out[1] = 0;
    out[3] = self->cell_height;
}
