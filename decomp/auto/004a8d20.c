#include "../types/display.h"

GAME_FN(0x4a8d20, THISCALL, void, Display_GetSize, (Display *self, uint32_t *out_width, uint32_t *out_height)) {
    *out_width = self->width;
    *out_height = self->height;
}
