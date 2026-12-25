#include "../types/font.h"

/* sets whether the font draws its text italic */
GAME_FN(0x5451b0, THISCALL, void, Font_SetItalic, (Font *font, uint32_t value)) {
    font->italic = (uint8_t)value;
}
