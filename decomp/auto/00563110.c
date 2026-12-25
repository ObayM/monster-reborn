#include "../types/text_layout.h"

/* Starts at the beginning of this string. */
GAME_FN(0x563110, THISCALL, void, TextStyle_SetText, (TextStyle *style, uint32_t value)) {
    style->text = (const char *)value;
    style->unknown_6c = value;
}
