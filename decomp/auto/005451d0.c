#include "../types/font.h"

GAME_FN(0x5451d0, THISCALL, void, Font_SetStrikeout, (Font *font, uint8_t value)) {
    font->strikeout = value;
}
