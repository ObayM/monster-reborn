#include "../types/font.h"

/* Sets the line height to match. */
GAME_FN(0x544b20, THISCALL, void, Font_SetHeight, (Font *self, uint32_t value)) {
    self->height = value;
    self->line_height = value;
}
