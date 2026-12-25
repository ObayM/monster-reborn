#include "../types/number_font.h"

/* the same drawing as NumberFont_Draw, but through the target's faded draw at vtable 0x80 while fade is below 0x100 */
static void DrawFadedGlyph(uint32_t target, Surface *glyphs, uint32_t x, uint32_t y, int32_t fade, int32_t *rect) {
    VCALL(target, 0x80, glyphs, x, y, fade, 0, rect, 0, 0);
}

GAME_FN(0x480500, THISCALL, int32_t, NumberFont_DrawFaded,
        (NumberFont *self, uint32_t target, uint32_t x, uint32_t y, int32_t value, int32_t fade, uint32_t plus, uint32_t step)) {
    if (fade >= 0x100) {
        return (int32_t)CALL(NumberFont_Draw, self, target, x, y, value, plus, step);
    }

    Surface *glyphs = self->glyphs;
    int32_t rect[4];
    rect[0] = glyphs->clip_left;
    rect[1] = glyphs->clip_top;
    rect[2] = glyphs->clip_right;
    rect[3] = glyphs->clip_bottom;
    int32_t width = (int32_t)CALL(NumberFont_GetDigitWidth, self);
    if (step == 0) step = width;
    int32_t remaining = (value ^ (value >> 31)) - (value >> 31);
    do {
        int32_t quotient = remaining / 10;
        x -= step;
        rect[0] = (remaining % 10) * width;
        rect[2] = rect[0] + width;
        DrawFadedGlyph(target, self->glyphs, x, y, fade, rect);
        remaining = quotient;
    } while (remaining != 0);

    if (self->columns >= 12) {
        if (value < 0) {
            rect[0] = width * 11;
            rect[2] = width * 12;
            x -= step;
            DrawFadedGlyph(target, self->glyphs, x, y, fade, rect);
            return (int32_t)x;
        }
        if ((plus & 0xff) != 0) {
            rect[0] = width * 10;
            rect[2] = width * 11;
            x -= step;
            DrawFadedGlyph(target, self->glyphs, x, y, fade, rect);
        }
    }
    return (int32_t)x;
}
