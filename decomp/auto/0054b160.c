#include "../types/mouse.h"

/* writes the cursor position into caller-supplied output pointers */
GAME_FN(0x54b160, THISCALL, uint32_t, MouseState_GetPos, (MouseState *self, uint32_t *out_x, uint32_t *out_y)) {
    *out_x = self->x;
    *out_y = self->y;
    return 0;
}
