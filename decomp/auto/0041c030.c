#include "../types/popup.h"

/* remembers where the window the control sits on is */
GAME_FN(0x41c030, THISCALL, void, Control_SetOrigin, (Control *self, int32_t x, int32_t y)) {
    self->origin_x = x;
    self->origin_y = y;
}
