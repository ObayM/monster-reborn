#include "../types/popup.h"

GAME_FN(0x41c070, THISCALL, uint32_t, Control_SetPosition, (Control *self, uint32_t x, uint32_t y)) {
    self->x = x;
    self->y = y;
    return x;
}
