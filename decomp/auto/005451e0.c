#include "../types/font.h"

/* sets the pixel offset the text is drawn at */
GAME_FN(0x5451e0, THISCALL, void, Font_SetOffset, (Font *font, uint32_t x, uint32_t y)) {
    font->offset_x = (int32_t)x;
    font->offset_y = (int32_t)y;
}
