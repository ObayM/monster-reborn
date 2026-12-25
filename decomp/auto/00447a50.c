#include "../types/button.h"

/* stores the button's position */
GAME_FN(0x447a50, THISCALL, uint32_t, Button_SetPos, (Button *self, int32_t x, int32_t y)) {
    self->x = x;
    self->y = y;
    return x;
}
