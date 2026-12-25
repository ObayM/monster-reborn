#include "../types/font.h"

/* stores the line height */
GAME_FN(0x544b60, THISCALL, void, Font_SetLineHeight, (Font *self, uint32_t value)) {
    self->line_height = value;
}
