#include "../types/button.h"

/* reads the button's position through two output parameters */
GAME_FN(0x447a70, THISCALL, void, Button_GetPos, (Button *self, int32_t *out_x, int32_t *out_y)) {
    *out_x = self->x;
    *out_y = self->y;
}
