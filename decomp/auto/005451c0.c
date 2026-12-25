#include "../types/font.h"

GAME_FN(0x5451c0, THISCALL, void, Font_SetUnderline, (Font *font, uint8_t value)) {
    font->underline = value;
}
