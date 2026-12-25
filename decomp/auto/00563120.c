#include "../types/text_layout.h"

/* Bytes read so far. */
GAME_FN(0x563120, THISCALL, uint32_t, TextStyle_GetPosition, (TextStyle *style)) {
    return (uint32_t)style->text - style->unknown_6c;
}
