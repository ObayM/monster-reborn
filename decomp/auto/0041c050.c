#include "../types/popup.h"

/* copies the window position fields into the two outputs */
GAME_FN(0x41c050, THISCALL, uint32_t, Control_GetOrigin, (Control *self, uint32_t *out_x, uint32_t *out_y)) {
    *out_x = self->origin_x;
    *out_y = self->origin_y;
    return self->origin_y;
}
