#include "../types/button.h"

/* reads both offsets before storing either of them, and returns the y offset */
GAME_FN(0x447ab0, THISCALL, uint32_t, Button_GetOffset, (Button *self, int32_t *out_x, int32_t *out_y)) {
    int32_t offset_x = self->offset_x;
    int32_t offset_y = self->offset_y;
    *out_x = offset_x;
    *out_y = offset_y;
    return offset_y;
}
