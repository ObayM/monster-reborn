#include "../types/popup.h"

/* computes a 10-column grid cell's pixel position into an output pair */
GAME_FN(0x442050, THISCALL, uint32_t, TypeDialog_GetCellPos, (Popup *self, uint32_t *out, int32_t index)) {
    int32_t column = index % 10;
    int32_t row = index / 10;

    out[0] = ((uint32_t)(column - 5) << 5) + self->x;
    out[1] = ((uint32_t)row << 5) + self->y - 0x20u;
    return (uint32_t)out;
}
