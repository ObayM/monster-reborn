#include "../types/number_font.h"

/* asks the glyph strip how tall its digits are */
GAME_FN(0x4801e0, THISCALL, uint32_t, NumberFont_GetHeight, (NumberFont *self)) {
    int32_t size[2] = { 0, 0 };
    Surface *glyphs = self->glyphs;
    VCALL(glyphs, SURFACE_GET_SIZE, &size[1], &size[0]);
    return size[0];
}
