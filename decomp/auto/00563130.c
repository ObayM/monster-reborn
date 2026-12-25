#include "../types/text_layout.h"

/* Sets the read position to unknown_6c plus delta. */
GAME_FN(0x563130, THISCALL, uint32_t, TextStyle_SetPosition, (TextStyle *style, int32_t delta)) {
    uint32_t position = style->unknown_6c + delta;
    style->text = (const char *)position;
    return position;
}
