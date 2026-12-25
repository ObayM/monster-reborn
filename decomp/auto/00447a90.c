#include "../types/button.h"

/* stores the button's drawing offset */
GAME_FN(0x447a90, THISCALL, uint32_t, Button_SetOffset, (Button *self, int32_t offset_x, int32_t offset_y)) {
    self->offset_x = offset_x;
    self->offset_y = offset_y;
    return offset_x;
}
