#include "../types/popup.h"

GAME_FN(0x41c090, THISCALL, uint32_t, Control_GetPosition, (Control *self, uint32_t *out_x, uint32_t *out_y)) {
    *out_x = self->x;
    *out_y = self->y;
    return self->y;
}
