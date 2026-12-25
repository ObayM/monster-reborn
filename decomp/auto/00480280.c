#include "../types/number_font.h"

/* draws one digit of the strip onto a surface, right aligned inside the given width */
GAME_FN(0x480280, THISCALL, uint32_t, NumberFont_DrawDigit,
        (NumberFont *self, Surface *target, uint32_t x, uint32_t y, uint32_t digit, uint32_t width))
{
    Surface *glyphs = self->glyphs;
    uint32_t rect[4] = { glyphs->clip_left, glyphs->clip_top, glyphs->clip_right, glyphs->clip_bottom };

    uint32_t glyph_width = CALL(NumberFont_GetDigitWidth, self);
    uint32_t used = width ? width : glyph_width;
    uint32_t left = x - used;

    uint32_t cell = glyph_width * digit;
    rect[0] = cell;
    rect[2] = cell + glyph_width;

    glyphs = self->glyphs;
    VCALL(target, SURFACE_COPY_KEYED, glyphs, left, y, rect, 0, 0);
    return left;
}
