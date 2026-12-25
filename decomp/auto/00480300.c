#include "../types/number_font.h"

/* like NumberFont_DrawDigit, but blends the digit with a fade level below 0x100 */
GAME_FN(0x480300, THISCALL, int32_t, NumberFont_DrawDigitFaded,
        (NumberFont *self, Surface *target, uint32_t x, uint32_t y, uint32_t digit, uint32_t fade, uint32_t width))
{
    if ((int32_t)fade >= 0x100) {
        return (int32_t)CALL(NumberFont_DrawDigit, self, target, x, y, digit, width);
    }

    Surface *glyphs = self->glyphs;
    uint32_t rect[4] = { glyphs->clip_left, glyphs->clip_top, glyphs->clip_right, glyphs->clip_bottom };

    uint32_t glyph_width = CALL(NumberFont_GetDigitWidth, self);
    uint32_t used = width ? width : glyph_width;
    uint32_t left = x - used;

    uint32_t cell = glyph_width * digit;
    rect[0] = cell;
    rect[2] = cell + glyph_width;

    glyphs = self->glyphs;
    VCALL(target, SURFACE_MIX2_KEYED, glyphs, left, y, fade, 0, rect, 0, 0);
    return (int32_t)left;
}
