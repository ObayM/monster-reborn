#include "../types/number_font.h"

/* draws a number right to left with the font's digit glyphs, then a minus or plus sign if the font has 12 columns */
GAME_FN(0x4803c0, THISCALL, int32_t, NumberFont_Draw, (NumberFont *self, uint32_t *target, int32_t x, int32_t y, int32_t value, uint32_t plus, int32_t step)) {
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
        x -= step;
        rect[0] = (remaining % 10) * width;
        rect[2] = rect[0] + width;
        VCALL(target, 0x08, self->glyphs, x, y, rect, 0, 0);
        remaining /= 10;
    } while (remaining != 0);
    if (self->columns >= 12) {
        if (value < 0) {
            rect[0] = width * 11;
            rect[2] = width * 12;
            x -= step;
            VCALL(target, 0x08, self->glyphs, x, y, rect, 0, 0);
            return x;
        }
        if ((plus & 0xff) != 0) {
            rect[0] = width * 10;
            rect[2] = width * 11;
            x -= step;
            VCALL(target, 0x08, self->glyphs, x, y, rect, 0, 0);
        }
    }
    return x;
}
