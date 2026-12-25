#include "../types/text_layout.h"

/* Letter size, the line height follows from it. */
GAME_FN(0x5630f0, THISCALL, void, TextStyle_SetSize, (TextStyle *style, uint32_t value)) {
    style->base_size = value;
    style->size = value;
    style->min_line_height = style->line_gap + value;
}
